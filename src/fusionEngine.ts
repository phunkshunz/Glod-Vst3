import {
  DEFAULT_FUSION_PARAMS,
  FusionParams,
  SignalSourceType,
  knobToColourHz,
  knobToDelayMs,
  knobToModHz,
} from './types';

/**
 * Generates an asymmetric triode vacuum tube transfer curve.
 * Produces rich even-order (2nd) harmonics at gentle drive and thick, unruly odd-order crunch when pushed.
 */
function makeTubeCurve(driveNorm: number): Float32Array<ArrayBuffer> {
  const samples = 2048;
  const curve = new Float32Array(new ArrayBuffer(samples * 4));
  const amount = Math.max(0, Math.min(1, driveNorm));
  const gain = 1.0 + Math.pow(amount, 1.35) * 14.0;
  // Asymmetric bias simulates single-ended tube grid conduction
  const bias = 0.08 + amount * 0.2;

  for (let i = 0; i < samples; i++) {
    const x = (i * 2) / samples - 1;
    const biased = x * gain + bias;
    // Soft knee positive saturation, slightly firmer negative curve
    let y: number;
    if (biased >= 0) {
      y = Math.tanh(biased * 1.12);
    } else {
      y = Math.tanh(biased * 0.88) * 1.06;
    }
    // Remove DC offset at zero input
    const dcZero = Math.tanh(bias * 1.12);
    curve[i] = Math.max(-1, Math.min(1, (y - dcZero) * (0.94 - amount * 0.14)));
  }
  return curve;
}

/**
 * Subtle asymmetric input preamp saturation simulating 20V ptp Eurorack headroom.
 */
function makePreampCurve(): Float32Array<ArrayBuffer> {
  const samples = 1024;
  const curve = new Float32Array(new ArrayBuffer(samples * 4));
  for (let i = 0; i < samples; i++) {
    const x = (i * 2) / samples - 1;
    curve[i] = Math.tanh(x * 1.35) / Math.tanh(1.35);
  }
  return curve;
}

export interface TelemetrySnapshot {
  lfoPhase: number; // 0..1 for green LED brightness
  envLevel: number; // 0..1 audio envelope for vacuum tube filament flicker
  inputLevel: number; // 0..1 input meter
  outputLevel: number; // 0..1 output meter
}

class FusionAudioEngine {
  private ctx: AudioContext | null = null;
  private initialized = false;

  private params: FusionParams = { ...DEFAULT_FUSION_PARAMS };
  private powered = true;
  private bypassed = false;
  private sourceRunning = false;
  private currentSource: SignalSourceType = 'pad';
  private masterGainValue = 0.8;

  // Signal path nodes
  private inputBus: GainNode | null = null;
  private inPreampGain: GainNode | null = null;
  private inPreampClip: WaveShaperNode | null = null;
  private dryGainL: GainNode | null = null;
  private dryGainR: GainNode | null = null;
  private delayL: DelayNode | null = null;
  private delayR: DelayNode | null = null;
  private bbdToneL: BiquadFilterNode | null = null;
  private bbdToneR: BiquadFilterNode | null = null;
  private tubeOutL: WaveShaperNode | null = null;
  private tubeOutR: WaveShaperNode | null = null;
  private dcBlockL: BiquadFilterNode | null = null;
  private dcBlockR: BiquadFilterNode | null = null;
  private colourFilterL: BiquadFilterNode | null = null;
  private colourFilterR: BiquadFilterNode | null = null;
  private feedbackGainL: GainNode | null = null;
  private feedbackGainR: GainNode | null = null;
  private fbLimiter: DynamicsCompressorNode | null = null;
  private wetGainL: GainNode | null = null;
  private wetGainR: GainNode | null = null;
  private phaseGainR: GainNode | null = null; // -1 for Vintage Stereo Ensemble
  private wetMerge: ChannelMergerNode | null = null;
  private dryMerge: ChannelMergerNode | null = null;
  private masterGain: GainNode | null = null;
  private safetyComp: DynamicsCompressorNode | null = null;

  // Analysers for scope & Lissajous stereo field
  private analyserL: AnalyserNode | null = null;
  private analyserR: AnalyserNode | null = null;
  private analyserIn: AnalyserNode | null = null;
  private splitter: ChannelSplitterNode | null = null;

  // Modulation loop (timer-driven smooth CV for ensemble/drift/S&H)
  private modIntervalId: number | null = null;
  private lfoPhase = 0;
  private shPhase = 0;
  private shValue = 0;
  private lastModTime = 0;
  private currentEnv = 0;
  private currentInLevel = 0;
  private currentOutLevel = 0;
  private warmupFactor = 1; // 0..1 tube heater warm-up
  private warmupTimerId: number | null = null;

  // Sound source nodes
  private sourceTimerId: number | null = null;
  private sourceStep = 0;
  private padOscs: Array<{ osc: OscillatorNode; gain: GainNode }> = [];
  private padFilter: BiquadFilterNode | null = null;
  private padMaster: GainNode | null = null;
  private micStream: MediaStream | null = null;
  private micNode: MediaStreamAudioSourceNode | null = null;
  private fileBuffer: AudioBuffer | null = null;
  private fileSource: AudioBufferSourceNode | null = null;
  private noiseBuffer: AudioBuffer | null = null;

  // Reusable typed arrays for telemetry
  private scopeBufL = new Float32Array(512);
  private scopeBufR = new Float32Array(512);
  private scopeBufIn = new Float32Array(256);

  public ensureContext(): AudioContext {
    if (!this.ctx) {
      const AudioCtx = window.AudioContext || (window as unknown as { webkitAudioContext: typeof AudioContext }).webkitAudioContext;
      this.ctx = new AudioCtx();
    }
    if (this.ctx.state === 'suspended') {
      void this.ctx.resume();
    }
    if (!this.initialized) {
      this.buildGraph(this.ctx);
      this.initialized = true;
      this.startModulationLoop();
    }
    return this.ctx;
  }

  private buildGraph(ctx: AudioContext): void {
    // Shared noise buffer for drums
    const nLen = Math.floor(ctx.sampleRate * 1.5);
    this.noiseBuffer = ctx.createBuffer(1, nLen, ctx.sampleRate);
    const nData = this.noiseBuffer.getChannelData(0);
    for (let i = 0; i < nLen; i++) {
      nData[i] = Math.random() * 2 - 1;
    }

    this.inputBus = ctx.createGain();
    this.inputBus.gain.value = 1;

    this.inPreampGain = ctx.createGain();
    this.inPreampClip = ctx.createWaveShaper();
    this.inPreampClip.curve = makePreampCurve();
    this.inPreampClip.oversample = '2x';

    this.analyserIn = ctx.createAnalyser();
    this.analyserIn.fftSize = 256;

    // Dry path (mono -> stereo)
    this.dryGainL = ctx.createGain();
    this.dryGainR = ctx.createGain();
    this.dryMerge = ctx.createChannelMerger(2);

    // Dual BBD delay lines
    this.delayL = ctx.createDelay(1.0);
    this.delayR = ctx.createDelay(1.0);

    // Subtle BBD clock rolloff filters
    this.bbdToneL = ctx.createBiquadFilter();
    this.bbdToneL.type = 'lowpass';
    this.bbdToneL.frequency.value = 9500;
    this.bbdToneR = ctx.createBiquadFilter();
    this.bbdToneR.type = 'lowpass';
    this.bbdToneR.frequency.value = 8800;

    // Tube overdrive waveshapers (4x oversampled for analog smoothness)
    this.tubeOutL = ctx.createWaveShaper();
    this.tubeOutR = ctx.createWaveShaper();
    this.tubeOutL.oversample = '4x';
    this.tubeOutR.oversample = '4x';
    const initCurve = makeTubeCurve(this.params.overdrive);
    this.tubeOutL.curve = initCurve;
    this.tubeOutR.curve = initCurve;

    // DC blocking highpass after asymmetric triode stage
    this.dcBlockL = ctx.createBiquadFilter();
    this.dcBlockL.type = 'highpass';
    this.dcBlockL.frequency.value = 24;
    this.dcBlockR = ctx.createBiquadFilter();
    this.dcBlockR.type = 'highpass';
    this.dcBlockR.frequency.value = 24;

    // COLOUR lowpass filter (adjustable from extreme dark to open)
    this.colourFilterL = ctx.createBiquadFilter();
    this.colourFilterL.type = 'lowpass';
    this.colourFilterL.Q.value = 1.6;
    this.colourFilterR = ctx.createBiquadFilter();
    this.colourFilterR.type = 'lowpass';
    this.colourFilterR.Q.value = 1.6;

    // Feedback path with gentle analog limiter so 90%+ self-oscillates musically
    this.feedbackGainL = ctx.createGain();
    this.feedbackGainR = ctx.createGain();
    this.fbLimiter = ctx.createDynamicsCompressor();
    this.fbLimiter.threshold.value = -8;
    this.fbLimiter.knee.value = 18;
    this.fbLimiter.ratio.value = 6;
    this.fbLimiter.attack.value = 0.004;
    this.fbLimiter.release.value = 0.08;

    // Wet path & Vintage Stereo Ensemble phase inverter on Right output
    this.wetGainL = ctx.createGain();
    this.wetGainR = ctx.createGain();
    this.phaseGainR = ctx.createGain();
    this.phaseGainR.gain.value = this.params.vintagePhaseInvert ? -1 : 1;
    this.wetMerge = ctx.createChannelMerger(2);

    // Master output safety compressor & gain
    this.safetyComp = ctx.createDynamicsCompressor();
    this.safetyComp.threshold.value = -3;
    this.safetyComp.knee.value = 12;
    this.safetyComp.ratio.value = 10;
    this.safetyComp.attack.value = 0.002;
    this.safetyComp.release.value = 0.1;

    this.masterGain = ctx.createGain();
    this.masterGain.gain.value = this.masterGainValue;

    // Stereo output analysers
    this.splitter = ctx.createChannelSplitter(2);
    this.analyserL = ctx.createAnalyser();
    this.analyserL.fftSize = 1024;
    this.analyserL.smoothingTimeConstant = 0.72;
    this.analyserR = ctx.createAnalyser();
    this.analyserR.fftSize = 1024;
    this.analyserR.smoothingTimeConstant = 0.72;

    // Connect Input Preamp
    this.inputBus.connect(this.inPreampGain);
    this.inPreampGain.connect(this.inPreampClip);
    this.inPreampClip.connect(this.analyserIn);

    // Connect Dry path
    this.inPreampClip.connect(this.dryGainL);
    this.inPreampClip.connect(this.dryGainR);
    this.dryGainL.connect(this.dryMerge, 0, 0);
    this.dryGainR.connect(this.dryMerge, 0, 1);

    // Connect BBD Delay + Tube Overdrive + Colour Filter (L)
    this.inPreampClip.connect(this.delayL);
    this.delayL.connect(this.bbdToneL);
    this.bbdToneL.connect(this.tubeOutL);
    this.tubeOutL.connect(this.dcBlockL);
    this.dcBlockL.connect(this.colourFilterL);
    this.colourFilterL.connect(this.wetGainL);
    this.wetGainL.connect(this.wetMerge, 0, 0);

    // Feedback Loop (L) — routes tube-driven & filtered signal back into delay input
    this.colourFilterL.connect(this.feedbackGainL);
    this.feedbackGainL.connect(this.fbLimiter);
    this.fbLimiter.connect(this.delayL);

    // Connect BBD Delay + Tube Overdrive + Colour Filter (R)
    this.inPreampClip.connect(this.delayR);
    this.delayR.connect(this.bbdToneR);
    this.bbdToneR.connect(this.tubeOutR);
    this.tubeOutR.connect(this.dcBlockR);
    this.dcBlockR.connect(this.colourFilterR);
    this.colourFilterR.connect(this.phaseGainR);
    this.phaseGainR.connect(this.wetGainR);
    this.wetGainR.connect(this.wetMerge, 0, 1);

    // Feedback Loop (R) — slight cross-thickness
    this.colourFilterR.connect(this.feedbackGainR);
    this.feedbackGainR.connect(this.delayR);

    // Sum Dry + Wet -> Safety Comp -> Master -> Analysers & Destination
    this.dryMerge.connect(this.safetyComp);
    this.wetMerge.connect(this.safetyComp);
    this.safetyComp.connect(this.masterGain);
    this.masterGain.connect(this.splitter);
    this.splitter.connect(this.analyserL, 0);
    this.splitter.connect(this.analyserR, 1);
    this.masterGain.connect(ctx.destination);

    this.applyAllParams();
  }

  public setParams(next: FusionParams): void {
    const prevDrive = this.params.overdrive;
    this.params = { ...next };
    if (!this.initialized || !this.ctx) return;
    if (Math.abs(next.overdrive - prevDrive) > 0.005) {
      const curve = makeTubeCurve(next.overdrive);
      if (this.tubeOutL) this.tubeOutL.curve = curve;
      if (this.tubeOutR) this.tubeOutR.curve = curve;
    }
    this.applyAllParams();
  }

  public setBypassed(bypassed: boolean): void {
    this.bypassed = bypassed;
    this.applyAllParams();
  }

  public setPowered(powered: boolean): void {
    if (this.powered === powered) return;
    this.powered = powered;
    if (this.warmupTimerId) {
      window.clearInterval(this.warmupTimerId);
      this.warmupTimerId = null;
    }

    if (!powered) {
      this.warmupFactor = 0;
      this.applyAllParams();
    } else {
      // Simulate cold tube heater warm-up over ~2.2 seconds
      this.warmupFactor = 0.05;
      const start = performance.now();
      const durationMs = 2200;
      this.warmupTimerId = window.setInterval(() => {
        const elapsed = performance.now() - start;
        const progress = Math.min(1, elapsed / durationMs);
        // Smooth ease-out curve representing filament reaching thermal equilibrium
        this.warmupFactor = Math.pow(progress, 0.72);
        this.applyAllParams();
        if (progress >= 1 && this.warmupTimerId) {
          window.clearInterval(this.warmupTimerId);
          this.warmupTimerId = null;
        }
      }, 40);
    }
  }

  public setMasterGain(val: number): void {
    this.masterGainValue = Math.max(0, Math.min(1, val));
    if (this.masterGain && this.ctx) {
      this.masterGain.gain.setTargetAtTime(this.masterGainValue, this.ctx.currentTime, 0.02);
    }
  }

  private applyAllParams(): void {
    if (!this.ctx || !this.initialized) return;
    const now = this.ctx.currentTime;
    const p = this.params;
    const activeFactor = this.powered && !this.bypassed ? this.warmupFactor : 0;

    // Input preamp gain (0..1 maps to silence..+12dB hot Eurorack drive)
    const inGain = p.inLevel < 0.01 ? 0 : Math.pow(p.inLevel, 1.35) * 3.2;
    this.inPreampGain?.gain.setTargetAtTime(inGain, now, 0.02);

    // Dry / Wet equal-power crossfade
    const wetMix = p.dryWet * activeFactor;
    const dryMix = this.powered && !this.bypassed ? Math.cos(wetMix * Math.PI * 0.5) : 1;
    const wetGainVal = Math.sin(wetMix * Math.PI * 0.5) * 1.15;

    this.dryGainL?.gain.setTargetAtTime(dryMix, now, 0.025);
    this.dryGainR?.gain.setTargetAtTime(dryMix, now, 0.025);
    this.wetGainL?.gain.setTargetAtTime(wetGainVal, now, 0.025);
    this.wetGainR?.gain.setTargetAtTime(wetGainVal, now, 0.025);

    // Vintage Stereo Ensemble out-of-phase right output
    this.phaseGainR?.gain.setTargetAtTime(p.vintagePhaseInvert ? -1 : 1, now, 0.015);

    // Lowpass COLOUR filter (dark extreme 180Hz -> bright open 15kHz)
    const cutoff = knobToColourHz(p.colour);
    const fbQ = 0.8 + p.feedback * 2.2;
    this.colourFilterL?.frequency.setTargetAtTime(cutoff, now, 0.025);
    this.colourFilterR?.frequency.setTargetAtTime(cutoff * 0.96, now, 0.025);
    this.colourFilterL?.Q.setTargetAtTime(fbQ, now, 0.04);
    this.colourFilterR?.Q.setTargetAtTime(fbQ, now, 0.04);

    // BBD clock darkening on longer delay times
    const bbdHighCut = p.range === 'short' ? 11000 : 5800 + (1 - p.delayTime) * 3500;
    this.bbdToneL?.frequency.setTargetAtTime(bbdHighCut, now, 0.04);
    this.bbdToneR?.frequency.setTargetAtTime(bbdHighCut * 0.92, now, 0.04);

    // Feedback (0..1 maps to 0..1.04 allowing musical tube-tamed self-oscillation)
    const fb = p.feedback * 1.02 * activeFactor;
    this.feedbackGainL?.gain.setTargetAtTime(fb, now, 0.02);
    this.feedbackGainR?.gain.setTargetAtTime(fb * 0.97, now, 0.02);
  }

  private startModulationLoop(): void {
    this.lastModTime = performance.now();
    if (this.modIntervalId) window.clearInterval(this.modIntervalId);

    this.modIntervalId = window.setInterval(() => {
      if (!this.ctx || !this.delayL || !this.delayR) return;
      const nowMs = performance.now();
      const dt = Math.min(0.08, (nowMs - this.lastModTime) / 1000);
      this.lastModTime = nowMs;

      const hz = knobToModHz(this.params.modFreq);
      this.lfoPhase = (this.lfoPhase + dt * hz) % 1;
      this.shPhase += dt * hz;

      // Update sample & hold value every cycle
      if (this.shPhase >= 1) {
        this.shPhase %= 1;
        this.shValue = Math.random() * 2 - 1;
      }

      // Measure input/output RMS envelope for LED, tube filament, and drift modulation
      if (this.analyserIn && this.analyserL) {
        this.analyserIn.getFloatTimeDomainData(this.scopeBufIn);
        let sumIn = 0;
        for (let i = 0; i < this.scopeBufIn.length; i++) {
          sumIn += this.scopeBufIn[i] * this.scopeBufIn[i];
        }
        const rmsIn = Math.min(1, Math.sqrt(sumIn / this.scopeBufIn.length) * 3.4);
        this.currentInLevel = this.currentInLevel * 0.7 + rmsIn * 0.3;

        this.analyserL.getFloatTimeDomainData(this.scopeBufL);
        let sumOut = 0;
        for (let i = 0; i < this.scopeBufL.length; i++) {
          sumOut += this.scopeBufL[i] * this.scopeBufL[i];
        }
        const rmsOut = Math.min(1, Math.sqrt(sumOut / this.scopeBufL.length) * 2.8);
        this.currentOutLevel = this.currentOutLevel * 0.72 + rmsOut * 0.28;
        this.currentEnv = Math.max(this.currentInLevel, this.currentOutLevel);
      }

      // Compute CV modulator value (-1..+1)
      let modValL = 0;
      let modValR = 0;
      const p2 = this.lfoPhase * Math.PI * 2;
      const tSec = nowMs / 1000;

      if (this.params.cvSource === 'lfo') {
        modValL = Math.sin(p2);
        modValR = Math.sin(p2 + Math.PI * 0.85);
      } else if (this.params.cvSource === 'ensemble') {
        // Classic string-synth dual-rate chorus (slow swell + faster shimmer)
        const fast = Math.sin(tSec * (5.2 + hz * 0.45) * Math.PI * 2) * 0.32;
        modValL = Math.sin(p2) * 0.72 + fast;
        modValR = Math.sin(p2 + 2.09) * 0.72 - fast;
      } else if (this.params.cvSource === 'drift') {
        // Organic tape wobble / envelope pitch bend
        const slow = Math.sin(p2) * 0.5 + Math.sin(p2 * 2.71 + 1.1) * 0.3;
        modValL = slow + this.currentInLevel * 0.45;
        modValR = -slow * 0.9 + this.currentInLevel * 0.2;
      } else {
        // Stepped sample & hold BBD clock jitter
        modValL = this.shValue;
        modValR = -this.shValue * 0.85;
      }

      // Base delay time in seconds
      const baseMs = knobToDelayMs(this.params.delayTime, this.params.range);
      const maxModMs = this.params.range === 'short' ? 7.5 : 18.0;
      const depthMs = this.params.cvLevel * maxModMs;
      // Slight analog BBD clock offset between L & R chips for stereo width
      const chipOffsetMs = this.params.range === 'short' ? 1.15 : 3.2;

      const dLSec = Math.max(0.0005, Math.min(0.95, (baseMs + modValL * depthMs) / 1000));
      const dRSec = Math.max(
        0.0005,
        Math.min(0.95, (baseMs + chipOffsetMs + modValR * depthMs) / 1000)
      );

      const audioNow = this.ctx.currentTime;
      this.delayL.delayTime.setTargetAtTime(dLSec, audioNow, 0.018);
      this.delayR.delayTime.setTargetAtTime(dRSec, audioNow, 0.018);
    }, 16);
  }

  public getTelemetry(): TelemetrySnapshot {
    return {
      lfoPhase: this.lfoPhase,
      envLevel: this.currentEnv,
      inputLevel: this.currentInLevel,
      outputLevel: this.currentOutLevel,
    };
  }

  public getScopeData(): { left: Float32Array; right: Float32Array } {
    if (this.analyserL && this.analyserR) {
      this.analyserL.getFloatTimeDomainData(this.scopeBufL);
      this.analyserR.getFloatTimeDomainData(this.scopeBufR);
    }
    return { left: this.scopeBufL, right: this.scopeBufR };
  }

  public getWarmupFactor(): number {
    return this.powered ? this.warmupFactor : 0;
  }

  public isSourceRunning(): boolean {
    return this.sourceRunning;
  }

  // ==================== Built-in Signal Sources ====================

  public async startSource(source: SignalSourceType): Promise<void> {
    const ctx = this.ensureContext();
    this.stopSource();
    this.currentSource = source;
    this.sourceRunning = true;
    this.sourceStep = 0;

    if (source === 'pad') {
      this.startPadDrone(ctx);
    } else if (source === 'bass') {
      this.startBassSequence(ctx);
    } else if (source === 'drums') {
      this.startDrumLoop(ctx);
    } else if (source === 'bell') {
      this.startFmBellArp(ctx);
    } else if (source === 'mic') {
      await this.startMicrophone(ctx);
    } else if (source === 'file') {
      this.startFileLoop(ctx);
    }
  }

  public stopSource(): void {
    this.sourceRunning = false;
    if (this.sourceTimerId) {
      window.clearInterval(this.sourceTimerId);
      this.sourceTimerId = null;
    }
    // Stop pad oscillators
    if (this.padOscs.length > 0 && this.ctx) {
      const now = this.ctx.currentTime;
      for (const item of this.padOscs) {
        try {
          item.gain.gain.setTargetAtTime(0.0001, now, 0.08);
          item.osc.stop(now + 0.25);
        } catch {
          // ignore
        }
      }
      this.padOscs = [];
    }
    if (this.micNode) {
      this.micNode.disconnect();
      this.micNode = null;
    }
    if (this.micStream) {
      this.micStream.getTracks().forEach((t) => t.stop());
      this.micStream = null;
    }
    if (this.fileSource) {
      try {
        this.fileSource.stop();
      } catch {
        // ignore
      }
      this.fileSource.disconnect();
      this.fileSource = null;
    }
  }

  public async loadAudioFile(file: File): Promise<string> {
    const ctx = this.ensureContext();
    const arrayBuf = await file.arrayBuffer();
    this.fileBuffer = await ctx.decodeAudioData(arrayBuf);
    if (this.sourceRunning && this.currentSource === 'file') {
      this.startFileLoop(ctx);
    }
    return file.name;
  }

  public hasLoadedFile(): boolean {
    return this.fileBuffer !== null;
  }

  /** Playable one-shot note trigger from the mini keyboard strip */
  public triggerOneShot(freq: number): void {
    const ctx = this.ensureContext();
    if (!this.inputBus) return;
    const now = ctx.currentTime;

    const osc = ctx.createOscillator();
    const mod = ctx.createOscillator();
    const modGain = ctx.createGain();
    const filt = ctx.createBiquadFilter();
    const env = ctx.createGain();

    osc.type = 'sawtooth';
    osc.frequency.setValueAtTime(freq, now);
    mod.type = 'sine';
    mod.frequency.setValueAtTime(freq * 2, now);
    modGain.gain.setValueAtTime(freq * 0.6, now);
    modGain.gain.exponentialRampToValueAtTime(1, now + 0.35);

    filt.type = 'lowpass';
    filt.Q.value = 3.5;
    filt.frequency.setValueAtTime(freq * 9, now);
    filt.frequency.exponentialRampToValueAtTime(Math.max(180, freq * 1.4), now + 0.45);

    env.gain.setValueAtTime(0.001, now);
    env.gain.linearRampToValueAtTime(0.32, now + 0.012);
    env.gain.exponentialRampToValueAtTime(0.001, now + 0.85);

    mod.connect(modGain);
    modGain.connect(osc.frequency);
    osc.connect(filt);
    filt.connect(env);
    env.connect(this.inputBus);

    osc.start(now);
    mod.start(now);
    osc.stop(now + 0.9);
    mod.stop(now + 0.9);
  }

  private startPadDrone(ctx: AudioContext): void {
    if (!this.inputBus) return;
    // Pure MONO chord pad — designed to explode into wide stereo with Vintage Ensemble!
    const chordHz = [110, 164.81, 220, 261.63, 329.63]; // Am9 mono chord
    this.padFilter = ctx.createBiquadFilter();
    this.padFilter.type = 'lowpass';
    this.padFilter.frequency.value = 1350;
    this.padFilter.Q.value = 2.0;

    this.padMaster = ctx.createGain();
    this.padMaster.gain.setValueAtTime(0.001, ctx.currentTime);
    this.padMaster.gain.exponentialRampToValueAtTime(0.28, ctx.currentTime + 0.35);

    this.padFilter.connect(this.padMaster);
    this.padMaster.connect(this.inputBus);

    this.padOscs = chordHz.map((freq, idx) => {
      const osc = ctx.createOscillator();
      osc.type = idx === 0 ? 'sawtooth' : idx % 2 === 0 ? 'sawtooth' : 'triangle';
      osc.frequency.value = freq;
      osc.detune.value = (idx - 2) * 3.5;
      const g = ctx.createGain();
      g.gain.value = idx === 0 ? 0.3 : 0.16;
      osc.connect(g);
      g.connect(this.padFilter!);
      osc.start();
      return { osc, gain: g };
    });

    // Subtle slow filter breathing
    this.sourceTimerId = window.setInterval(() => {
      if (!this.padFilter || !this.ctx) return;
      const t = performance.now() / 1000;
      const cutoff = 950 + Math.sin(t * 0.45) * 480;
      this.padFilter.frequency.setTargetAtTime(cutoff, this.ctx.currentTime, 0.1);
    }, 60);
  }

  private startBassSequence(ctx: AudioContext): void {
    const notes = [55, 55, 82.41, 55, 65.41, 55, 73.42, 65.41]; // A1 gritty mono bass
    const playStep = () => {
      if (!this.inputBus || !this.ctx) return;
      const now = this.ctx.currentTime;
      const freq = notes[this.sourceStep % notes.length];
      const accent = this.sourceStep % 4 === 0;
      this.sourceStep++;

      const osc = ctx.createOscillator();
      osc.type = 'sawtooth';
      osc.frequency.setValueAtTime(freq, now);

      const sub = ctx.createOscillator();
      sub.type = 'square';
      sub.frequency.setValueAtTime(freq * 0.5, now);

      const filt = ctx.createBiquadFilter();
      filt.type = 'lowpass';
      filt.Q.value = accent ? 6.5 : 3.2;
      filt.frequency.setValueAtTime(accent ? 1900 : 880, now);
      filt.frequency.exponentialRampToValueAtTime(140, now + 0.2);

      const env = ctx.createGain();
      env.gain.setValueAtTime(0.001, now);
      env.gain.linearRampToValueAtTime(accent ? 0.42 : 0.3, now + 0.008);
      env.gain.exponentialRampToValueAtTime(0.001, now + 0.24);

      osc.connect(filt);
      sub.connect(filt);
      filt.connect(env);
      env.connect(this.inputBus);

      osc.start(now);
      sub.start(now);
      osc.stop(now + 0.26);
      sub.stop(now + 0.26);
    };

    playStep();
    this.sourceTimerId = window.setInterval(playStep, 230); // ~130 BPM 8ths
  }

  private startDrumLoop(ctx: AudioContext): void {
    const playStep = () => {
      if (!this.inputBus || !this.ctx || !this.noiseBuffer) return;
      const now = this.ctx.currentTime;
      const step = this.sourceStep % 16;
      this.sourceStep++;

      // Punchy industrial kick
      if (step === 0 || step === 4 || step === 8 || step === 12 || step === 14) {
        const osc = ctx.createOscillator();
        const env = ctx.createGain();
        osc.type = 'sine';
        osc.frequency.setValueAtTime(155, now);
        osc.frequency.exponentialRampToValueAtTime(42, now + 0.14);
        env.gain.setValueAtTime(0.55, now);
        env.gain.exponentialRampToValueAtTime(0.001, now + 0.24);
        osc.connect(env);
        env.connect(this.inputBus);
        osc.start(now);
        osc.stop(now + 0.25);
      }

      // Snare / metallic clap
      if (step === 4 || step === 12) {
        const src = ctx.createBufferSource();
        src.buffer = this.noiseBuffer;
        const bp = ctx.createBiquadFilter();
        bp.type = 'bandpass';
        bp.frequency.value = 1850;
        bp.Q.value = 0.85;
        const env = ctx.createGain();
        env.gain.setValueAtTime(0.38, now);
        env.gain.exponentialRampToValueAtTime(0.001, now + 0.15);
        src.connect(bp);
        bp.connect(env);
        env.connect(this.inputBus);
        src.start(now);
        src.stop(now + 0.16);
      }

      // Tight hi-hat
      if (step % 2 === 0 || step === 7 || step === 15) {
        const src = ctx.createBufferSource();
        src.buffer = this.noiseBuffer;
        const hp = ctx.createBiquadFilter();
        hp.type = 'highpass';
        hp.frequency.value = 6800;
        const env = ctx.createGain();
        const open = step === 2 || step === 10;
        env.gain.setValueAtTime(open ? 0.18 : 0.11, now);
        env.gain.exponentialRampToValueAtTime(0.001, now + (open ? 0.12 : 0.045));
        src.connect(hp);
        hp.connect(env);
        env.connect(this.inputBus);
        src.start(now);
        src.stop(now + 0.14);
      }
    };

    playStep();
    this.sourceTimerId = window.setInterval(playStep, 122); // ~123 BPM 16ths
  }

  private startFmBellArp(ctx: AudioContext): void {
    const notes = [220, 261.63, 329.63, 392.0, 440, 523.25, 392.0, 329.63];
    const playStep = () => {
      if (!this.inputBus || !this.ctx) return;
      const now = this.ctx.currentTime;
      const freq = notes[this.sourceStep % notes.length];
      this.sourceStep++;

      const carrier = ctx.createOscillator();
      const mod = ctx.createOscillator();
      const modGain = ctx.createGain();
      const env = ctx.createGain();

      carrier.type = 'sine';
      carrier.frequency.setValueAtTime(freq, now);
      mod.type = 'sine';
      mod.frequency.setValueAtTime(freq * 3.01, now);

      modGain.gain.setValueAtTime(freq * 2.2, now);
      modGain.gain.exponentialRampToValueAtTime(2, now + 0.45);

      env.gain.setValueAtTime(0.001, now);
      env.gain.linearRampToValueAtTime(0.26, now + 0.006);
      env.gain.exponentialRampToValueAtTime(0.001, now + 0.9);

      mod.connect(modGain);
      modGain.connect(carrier.frequency);
      carrier.connect(env);
      env.connect(this.inputBus);

      carrier.start(now);
      mod.start(now);
      carrier.stop(now + 0.95);
      mod.stop(now + 0.95);
    };

    playStep();
    this.sourceTimerId = window.setInterval(playStep, 310);
  }

  private async startMicrophone(ctx: AudioContext): Promise<void> {
    if (!this.inputBus || !navigator.mediaDevices?.getUserMedia) return;
    try {
      this.micStream = await navigator.mediaDevices.getUserMedia({ audio: true });
      this.micNode = ctx.createMediaStreamSource(this.micStream);
      this.micNode.connect(this.inputBus);
    } catch {
      this.sourceRunning = false;
      throw new Error('Kunde inte aktivera mikrofonen');
    }
  }

  private startFileLoop(ctx: AudioContext): void {
    if (!this.inputBus || !this.fileBuffer) return;
    this.fileSource = ctx.createBufferSource();
    this.fileSource.buffer = this.fileBuffer;
    this.fileSource.loop = true;
    this.fileSource.connect(this.inputBus);
    this.fileSource.start();
  }
}

export const fusionEngine = new FusionAudioEngine();
