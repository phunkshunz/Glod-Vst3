export type Lang = 'sv' | 'en';

export interface Translations {
  appSubtitle: string;
  startAudio: string;
  stopAudio: string;
  bypass: string;
  bypassActive: string;
  powerOn: string;
  powerOff: string;
  warmingUp: string;
  reset: string;
  savePatch: string;
  deletePatch: string;
  outputLevel: string;
  psuLabel: string;
  tabs: {
    plugin: string;
    scope: string;
    patches: string;
    source: string;
  };
  panel: {
    subtitle: string;
    bbdStage: string;
    tubeCaption: string;
    lfoPulse: string;
    secDelay: string;
    secMod: string;
    time: string;
    maxShort: string;
    maxLong: string;
    feedback: string;
    selfOsc: string;
    drive: string;
    dualPot: string;
    colour: string;
    lowpass: string;
    input: string;
    maxVpp: string;
    lfoRate: string;
    modDepth: string;
    cvAtten: string;
    mix: string;
    dryWet: string;
    jackIn: string;
    jackCv: string;
    jackOutL: string;
    jackOutR: string;
    jackInTitle: string;
    jackCvTitle: string;
    jackOutLTitle: string;
    jackOutRTitleInv: string;
    jackOutRTitleNorm: string;
    moduleCode: string;
  };
  source: {
    title: string;
    audition: string;
    cvSource: string;
    phaseTitle: string;
    phaseDesc: string;
    on: string;
    off: string;
    activeFile: string;
    loadFile: string;
    items: Record<'pad' | 'bass' | 'drums' | 'bell' | 'mic' | 'file', { label: string; hint: string }>;
    cvItems: Record<'ensemble' | 'lfo' | 'drift' | 'sh', string>;
  };
  scope: {
    title: string;
    stereo: string;
    wave: string;
    midHint: string;
    delay: string;
    lfo: string;
    colour: string;
    feedback: string;
  };
  patches: {
    title: string;
    userPrefix: string;
    saved: (name: string) => string;
    resetMsg: string;
    micError: string;
    fileError: string;
    loadedFile: (name: string) => string;
    sourceError: string;
  };
}

export const TEXT: Record<Lang, Translations> = {
  sv: {
    appSubtitle: 'Rör-BBD · Flanger · Stereokör',
    startAudio: 'Starta ljud',
    stopAudio: 'Stoppa ljud',
    bypass: 'Bypass',
    bypassActive: 'Bypass på',
    powerOn: 'Ström på',
    powerOff: 'Ström av',
    warmingUp: 'Värmer rör…',
    reset: 'Återställ',
    savePatch: 'Spara patch',
    deletePatch: 'Ta bort patch',
    outputLevel: 'Utgång',
    psuLabel: 'Rörström (±12 V)',
    tabs: {
      plugin: 'Modul',
      scope: 'Oscilloskop',
      patches: 'Patchar',
      source: 'Signalkälla',
    },
    panel: {
      subtitle: 'RÖR-BBD · FLANGER · STEREOKÖR',
      bbdStage: 'BBD-STEG',
      tubeCaption: '6N2P TRIOD-STEG · UTGÅNG & ÅTERKOPPLING',
      lfoPulse: 'LFO-PULS',
      secDelay: '01 · EKO & RÖRMÄTTNAD',
      secMod: '02 · INGÅNG, MODULATION & MIX',
      time: 'TID',
      maxShort: 'max 20 ms',
      maxLong: 'max 200 ms',
      feedback: 'ÅTERKOPPLING',
      selfOsc: 'självsväng',
      drive: 'RÖRDRIV',
      dualPot: 'dubbelpot',
      colour: 'FÄRG',
      lowpass: 'lågpass',
      input: 'INGÅNG',
      maxVpp: 'upp till 20 Vpp',
      lfoRate: 'LFO-TAKT',
      modDepth: 'MOD-DJUP',
      cvAtten: 'CV-dämpare',
      mix: 'MIX',
      dryWet: 'torr / våt',
      jackIn: 'IN',
      jackCv: 'CV',
      jackOutL: 'UT V',
      jackOutR: 'UT H',
      jackInTitle: 'Ljudingång (upp till 20 Vpp)',
      jackCvTitle: 'CV-källa (klicka för att byta)',
      jackOutLTitle: 'Vänster utgång (normal fas +)',
      jackOutRTitleInv: 'Höger utgång (motfas − för bred stereokör)',
      jackOutRTitleNorm: 'Höger utgång (normal fas +)',
      moduleCode: 'VST3 · MAC / WIN / LINUX',
    },
    source: {
      title: 'Testsignal',
      audition: 'Provspela toner',
      cvSource: 'Modulationskälla (CV)',
      phaseTitle: 'Motfasad stereokör',
      phaseDesc: 'Inverterar höger fördröjd kanal (−180°)',
      on: 'På',
      off: 'Av',
      activeFile: 'Aktiv fil',
      loadFile: 'Välj ljudfil',
      items: {
        pad: { label: 'Mono Pad', hint: 'Breddas direkt av motfasad stereokör' },
        bass: { label: 'Analog Bas', hint: 'Grov mono-bas för rördriv' },
        drums: { label: 'Trumloop', hint: 'Industriella slag för flanger & eko' },
        bell: { label: 'FM-Klocka', hint: 'Kristallina toner in i BBD-loopen' },
        mic: { label: 'Mikrofon', hint: 'Live-ingång från din dator' },
        file: { label: 'Ljudfil', hint: 'Ladda upp WAV / MP3 / OGG' },
      },
      cvItems: {
        ensemble: 'Dubbel-LFO (Kör)',
        lfo: 'Intern LFO',
        drift: 'Analog drift + Env',
        sh: 'Sample & Hold',
      },
    },
    scope: {
      title: 'Oscilloskop',
      stereo: 'Stereofält',
      wave: 'Vågform L/R',
      midHint: 'Mitten: Mono · Bredd: Kör',
      delay: 'Fördröjning',
      lfo: 'LFO-takt',
      colour: 'Lågpass (Färg)',
      feedback: 'Återkoppling',
    },
    patches: {
      title: 'Patchar & Presets',
      userPrefix: 'Egen patch',
      saved: (name) => `Sparade "${name}"`,
      resetMsg: 'Återställde till grundläge',
      micError: 'Kunde inte starta mikrofonen. Kontrollera behörigheter.',
      fileError: 'Kunde inte avkoda ljudfilen.',
      loadedFile: (name) => `Laddade ${name}`,
      sourceError: 'Kunde inte starta ljudkällan.',
    },
  },
  en: {
    appSubtitle: 'Tube BBD · Flanger · Stereo Chorus',
    startAudio: 'Play Audio',
    stopAudio: 'Stop Audio',
    bypass: 'Bypass',
    bypassActive: 'Bypassed',
    powerOn: 'Power On',
    powerOff: 'Power Off',
    warmingUp: 'Warming…',
    reset: 'Reset',
    savePatch: 'Save Patch',
    deletePatch: 'Delete patch',
    outputLevel: 'Output',
    psuLabel: 'Tube Rail (±12 V)',
    tabs: {
      plugin: 'Module',
      scope: 'Scope',
      patches: 'Patches',
      source: 'Input',
    },
    panel: {
      subtitle: 'TUBE BBD · FLANGER · STEREO CHORUS',
      bbdStage: 'BBD STAGE',
      tubeCaption: '6N2P TRIODE STAGE · OUTPUT & FEEDBACK',
      lfoPulse: 'LFO PULSE',
      secDelay: '01 · DELAY & TUBE DRIVE',
      secMod: '02 · INPUT, MODULATION & MIX',
      time: 'TIME',
      maxShort: 'max 20 ms',
      maxLong: 'max 200 ms',
      feedback: 'FEEDBACK',
      selfOsc: 'self-osc',
      drive: 'DRIVE',
      dualPot: 'dual pot',
      colour: 'COLOUR',
      lowpass: 'lowpass',
      input: 'INPUT',
      maxVpp: 'up to 20 Vpp',
      lfoRate: 'LFO RATE',
      modDepth: 'MOD DEPTH',
      cvAtten: 'CV atten.',
      mix: 'MIX',
      dryWet: 'dry / wet',
      jackIn: 'IN',
      jackCv: 'CV',
      jackOutL: 'OUT L',
      jackOutR: 'OUT R',
      jackInTitle: 'Audio input (up to 20 Vpp)',
      jackCvTitle: 'CV source (click to cycle)',
      jackOutLTitle: 'Left output (normal phase +)',
      jackOutRTitleInv: 'Right output (inverted − for wide stereo chorus)',
      jackOutRTitleNorm: 'Right output (normal phase +)',
      moduleCode: 'VST3 · MAC / WIN / LINUX',
    },
    source: {
      title: 'Test Signal',
      audition: 'Trigger Notes',
      cvSource: 'Modulation Source (CV)',
      phaseTitle: 'Out-of-Phase Chorus',
      phaseDesc: 'Inverts right delayed channel (−180°)',
      on: 'On',
      off: 'Off',
      activeFile: 'Active file',
      loadFile: 'Choose audio file',
      items: {
        pad: { label: 'Mono Pad', hint: 'Opens wide with inverted stereo chorus' },
        bass: { label: 'Analog Bass', hint: 'Thick mono bass for tube overdrive' },
        drums: { label: 'Drum Loop', hint: 'Punchy drums for flanger & slapback' },
        bell: { label: 'FM Bell', hint: 'Bright tones feeding the BBD loop' },
        mic: { label: 'Microphone', hint: 'Live input from your computer' },
        file: { label: 'Audio File', hint: 'Load WAV / MP3 / OGG' },
      },
      cvItems: {
        ensemble: 'Dual-LFO (Chorus)',
        lfo: 'Internal LFO',
        drift: 'Analog Drift + Env',
        sh: 'Sample & Hold',
      },
    },
    scope: {
      title: 'Oscilloscope',
      stereo: 'Stereo Field',
      wave: 'L/R Wave',
      midHint: 'Center: Mono · Width: Chorus',
      delay: 'Delay Time',
      lfo: 'LFO Rate',
      colour: 'Lowpass (Colour)',
      feedback: 'Feedback',
    },
    patches: {
      title: 'Patches & Presets',
      userPrefix: 'User Patch',
      saved: (name) => `Saved "${name}"`,
      resetMsg: 'Reset to default patch',
      micError: 'Could not start microphone. Check permissions.',
      fileError: 'Could not decode the audio file.',
      loadedFile: (name) => `Loaded ${name}`,
      sourceError: 'Could not start audio source.',
    },
  },
};
