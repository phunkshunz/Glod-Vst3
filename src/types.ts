export type DelayRange = 'short' | 'long';

export type CvSourceType = 'lfo' | 'ensemble' | 'drift' | 'sh';

export type SignalSourceType = 'pad' | 'bass' | 'drums' | 'bell' | 'mic' | 'file';

export interface FusionParams {
  /** 0..1 mapped logarithmically to 0.1Hz..30Hz */
  modFreq: number;
  /** 0..1 tube overdrive in delay output & feedback path */
  overdrive: number;
  /** 0..1 input preamp level (virtual up to 20V ptp) */
  inLevel: number;
  /** 0..1 CV modulation depth attenuator */
  cvLevel: number;
  /** 0..1 delay time (SHORT: 1..20ms, LONG: 10..200ms) */
  delayTime: number;
  /** SHORT (max 20ms) or LONG (max 200ms) */
  range: DelayRange;
  /** 0..1 feedback (can push into warm self-oscillation) */
  feedback: number;
  /** 0..1 lowpass filter colour (0 = dark extreme, 1 = bright open) */
  colour: number;
  /** 0..1 dry/wet mix */
  dryWet: number;
  /** CV input patch source */
  cvSource: CvSourceType;
  /** Right channel phase invert for authentic Vintage Stereo Ensemble */
  vintagePhaseInvert: boolean;
}

export interface FusionPreset {
  id: string;
  name: string;
  category: 'Ensemble' | 'Flanger' | 'Delay' | 'Overdrive' | 'User';
  description: string;
  params: FusionParams;
  isUser?: boolean;
}

export const DEFAULT_FUSION_PARAMS: FusionParams = {
  modFreq: 0.28,       // ~0.6 Hz slow lush swirl
  overdrive: 0.34,     // warm tube sheen
  inLevel: 0.68,       // healthy Eurorack level
  cvLevel: 0.62,       // deep stereo ensemble modulation
  delayTime: 0.42,     // ~7ms in SHORT mode
  range: 'short',
  feedback: 0.32,      // gentle thickening
  colour: 0.58,        // warm vintage roll-off
  dryWet: 0.52,        // classic 50/50 ensemble blend
  cvSource: 'ensemble',
  vintagePhaseInvert: true,
};

/** Helper: map 0..1 knob to 0.1Hz..30Hz logarithmic LFO rate */
export function knobToModHz(norm: number): number {
  const clamped = Math.max(0, Math.min(1, norm));
  return 0.1 * Math.pow(300, clamped);
}

/** Helper: map 0..1 knob to ms based on SHORT (20ms) or LONG (200ms) switch */
export function knobToDelayMs(norm: number, range: DelayRange): number {
  const clamped = Math.max(0, Math.min(1, norm));
  if (range === 'short') {
    // 1.0 ms to 20.0 ms with smooth musical taper
    return 1.0 + Math.pow(clamped, 1.35) * 19.0;
  }
  // 10.0 ms to 200.0 ms
  return 10.0 + Math.pow(clamped, 1.45) * 190.0;
}

/** Helper: map 0..1 COLOUR knob to lowpass cutoff Hz (180Hz..15000Hz) */
export function knobToColourHz(norm: number): number {
  const clamped = Math.max(0, Math.min(1, norm));
  return 180 * Math.pow(15000 / 180, clamped);
}

/** Helper: format knob value for subtle hover/drag readout */
export function formatParamValue(
  key: keyof FusionParams,
  value: number,
  range: DelayRange
): string {
  switch (key) {
    case 'modFreq': {
      const hz = knobToModHz(value);
      return hz < 10 ? `${hz.toFixed(2)} Hz` : `${hz.toFixed(1)} Hz`;
    }
    case 'delayTime': {
      const ms = knobToDelayMs(value, range);
      return ms < 10 ? `${ms.toFixed(2)} ms` : `${ms.toFixed(1)} ms`;
    }
    case 'colour': {
      const hz = knobToColourHz(value);
      return hz >= 1000 ? `${(hz / 1000).toFixed(1)} kHz` : `${Math.round(hz)} Hz`;
    }
    case 'feedback':
      return `${Math.round(value * 110)}%`;
    case 'overdrive':
      return `${Math.round(value * 100)}%`;
    case 'inLevel':
      return `${(value * 20).toFixed(1)} Vpp`;
    case 'cvLevel':
      return `${Math.round(value * 100)}%`;
    case 'dryWet':
      return `${Math.round(value * 100)}%`;
    default:
      return `${Math.round(value * 100)}%`;
  }
}
