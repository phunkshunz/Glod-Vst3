import React, { useCallback, useEffect, useRef, useState } from 'react';
import {
  Activity,
  ChevronLeft,
  ChevronRight,
  Download,
  FolderOpen,
  Mic,
  Pause,
  Play,
  Power,
  RotateCcw,
  Save,
  SlidersHorizontal,
  Trash2,
  Upload,
  Volume2,
  Waves,
} from 'lucide-react';
import { downloadGlodZip } from './fusion/exportZip';
import { fusionEngine } from './fusion/fusionEngine';
import { Lang, TEXT } from './fusion/i18n';
import { FACTORY_PRESETS } from './fusion/presets';
import {
  CvSourceType,
  DEFAULT_FUSION_PARAMS,
  FusionParams,
  FusionPreset,
  SignalSourceType,
  formatParamValue,
} from './fusion/types';
import { FusionModulePanel } from './components/fusion/FusionModulePanel';
import { StereoScope } from './components/fusion/StereoScope';

const STORAGE_KEY = 'glod_bbd_user_presets_v1';
const LANG_KEY = 'glod_bbd_lang_v1';

type PluginTab = 'plugin' | 'scope' | 'patches' | 'source';

const SOURCE_IDS: SignalSourceType[] = ['pad', 'bass', 'drums', 'bell', 'mic', 'file'];
const CV_IDS: CvSourceType[] = ['ensemble', 'lfo', 'drift', 'sh'];

const KEYBOARD_NOTES: Array<{ label: string; freq: number; sharp?: boolean }> = [
  { label: 'A', freq: 110.0 },
  { label: 'A#', freq: 116.54, sharp: true },
  { label: 'B', freq: 123.47 },
  { label: 'C', freq: 130.81 },
  { label: 'C#', freq: 138.59, sharp: true },
  { label: 'D', freq: 146.83 },
  { label: 'D#', freq: 155.56, sharp: true },
  { label: 'E', freq: 164.81 },
  { label: 'F', freq: 174.61 },
  { label: 'G', freq: 196.0 },
  { label: 'A', freq: 220.0 },
];

export default function App() {
  const [lang, setLang] = useState<Lang>(() => {
    try {
      const saved = localStorage.getItem(LANG_KEY);
      return saved === 'en' || saved === 'sv' ? saved : 'sv';
    } catch {
      return 'sv';
    }
  });
  const t = TEXT[lang];

  const [tab, setTab] = useState<PluginTab>('plugin');
  const [params, setParams] = useState<FusionParams>(DEFAULT_FUSION_PARAMS);
  const [powered, setPowered] = useState<boolean>(true);
  const [bypassed, setBypassed] = useState<boolean>(false);
  const [source, setSource] = useState<SignalSourceType>('pad');
  const [playing, setPlaying] = useState<boolean>(false);
  const [masterVol, setMasterVol] = useState<number>(0.78);
  const [loadedFileName, setLoadedFileName] = useState<string | null>(null);
  const [activePresetId, setActivePresetId] = useState<string>('vintage-ensemble');
  const [presetFilter, setPresetFilter] = useState<'All' | FusionPreset['category']>('All');
  const [statusMessage, setStatusMessage] = useState<string | null>(null);

  const [userPresets, setUserPresets] = useState<FusionPreset[]>(() => {
    try {
      const raw = localStorage.getItem(STORAGE_KEY);
      return raw ? (JSON.parse(raw) as FusionPreset[]) : [];
    } catch {
      return [];
    }
  });

  const [lfoPhase, setLfoPhase] = useState<number>(0);
  const [envLevel, setEnvLevel] = useState<number>(0);
  const [warmup, setWarmup] = useState<number>(1);

  const fileInputRef = useRef<HTMLInputElement | null>(null);
  const statusTimerRef = useRef<number | null>(null);

  const notify = useCallback((msg: string) => {
    setStatusMessage(msg);
    if (statusTimerRef.current) window.clearTimeout(statusTimerRef.current);
    statusTimerRef.current = window.setTimeout(() => setStatusMessage(null), 2400);
  }, []);

  const handleSetLang = useCallback((next: Lang) => {
    setLang(next);
    try {
      localStorage.setItem(LANG_KEY, next);
    } catch {
      // ignore
    }
  }, []);

  useEffect(() => {
    fusionEngine.setParams(params);
  }, [params]);

  useEffect(() => {
    fusionEngine.setBypassed(bypassed);
  }, [bypassed]);

  useEffect(() => {
    fusionEngine.setPowered(powered);
  }, [powered]);

  useEffect(() => {
    fusionEngine.setMasterGain(masterVol);
  }, [masterVol]);

  useEffect(() => {
    let rafId = 0;
    const tick = () => {
      const snap = fusionEngine.getTelemetry();
      setLfoPhase(snap.lfoPhase);
      setEnvLevel(snap.envLevel);
      setWarmup(fusionEngine.getWarmupFactor());
      rafId = window.requestAnimationFrame(tick);
    };
    rafId = window.requestAnimationFrame(tick);
    return () => window.cancelAnimationFrame(rafId);
  }, []);

  useEffect(() => {
    return () => {
      fusionEngine.stopSource();
    };
  }, []);

  const allPresets = [...userPresets, ...FACTORY_PRESETS];

  const updateParam = useCallback(
    <K extends keyof FusionParams>(key: K, value: FusionParams[K]) => {
      setParams((prev) => ({ ...prev, [key]: value }));
      setActivePresetId('');
    },
    []
  );

  const handleCycleCvSource = useCallback(() => {
    const idx = CV_IDS.indexOf(params.cvSource);
    const next = CV_IDS[(idx + 1) % CV_IDS.length];
    updateParam('cvSource', next);
    notify(`CV: ${t.source.cvItems[next]}`);
  }, [notify, params.cvSource, t.source.cvItems, updateParam]);

  const handleTogglePlay = useCallback(async () => {
    if (playing) {
      fusionEngine.stopSource();
      setPlaying(false);
      return;
    }

    if (source === 'file' && !fusionEngine.hasLoadedFile()) {
      fileInputRef.current?.click();
      return;
    }

    try {
      await fusionEngine.startSource(source);
      setPlaying(true);
    } catch {
      setPlaying(false);
      notify(t.patches.micError);
    }
  }, [notify, playing, source, t.patches.micError]);

  const handleSelectSource = useCallback(
    async (next: SignalSourceType) => {
      setSource(next);
      if (next === 'file' && !fusionEngine.hasLoadedFile()) {
        fileInputRef.current?.click();
        return;
      }
      if (playing) {
        try {
          await fusionEngine.startSource(next);
        } catch {
          setPlaying(false);
          notify(t.patches.sourceError);
        }
      }
    },
    [notify, playing, t.patches.sourceError]
  );

  const handleFileChange = useCallback(
    async (e: React.ChangeEvent<HTMLInputElement>) => {
      const file = e.target.files?.[0];
      if (!file) return;
      try {
        const name = await fusionEngine.loadAudioFile(file);
        setLoadedFileName(name);
        setSource('file');
        await fusionEngine.startSource('file');
        setPlaying(true);
        notify(t.patches.loadedFile(name));
      } catch {
        notify(t.patches.fileError);
      }
    },
    [notify, t.patches]
  );

  const handleLoadPreset = useCallback((preset: FusionPreset) => {
    setParams({ ...preset.params });
    setActivePresetId(preset.id);
  }, []);

  const handleStepPreset = useCallback(
    (delta: number) => {
      const idx = allPresets.findIndex((p) => p.id === activePresetId);
      const nextIdx =
        idx === -1
          ? 0
          : (idx + delta + allPresets.length) % allPresets.length;
      handleLoadPreset(allPresets[nextIdx]);
    },
    [activePresetId, allPresets, handleLoadPreset]
  );

  const handleSavePreset = useCallback(() => {
    const id = `user-${Date.now()}`;
    const num = userPresets.length + 1;
    const newPreset: FusionPreset = {
      id,
      name: `${t.patches.userPrefix} ${num}`,
      category: 'User',
      description: `${params.range === 'short' ? '1024' : '4096'} · ${t.panel.drive} ${Math.round(params.overdrive * 100)}%`,
      params: { ...params },
      isUser: true,
    };
    const next = [newPreset, ...userPresets];
    setUserPresets(next);
    setActivePresetId(id);
    try {
      localStorage.setItem(STORAGE_KEY, JSON.stringify(next));
    } catch {
      // ignore
    }
    notify(t.patches.saved(newPreset.name));
  }, [notify, params, t.panel.drive, t.patches, userPresets]);

  const handleDeleteUserPreset = useCallback(
    (id: string) => {
      const next = userPresets.filter((p) => p.id !== id);
      setUserPresets(next);
      if (activePresetId === id) setActivePresetId('');
      try {
        localStorage.setItem(STORAGE_KEY, JSON.stringify(next));
      } catch {
        // ignore
      }
    },
    [activePresetId, userPresets]
  );

  const negRailMa = !powered ? 0 : Math.round(185 + (1 - warmup) * 65);

  const tabItems: Array<{ id: PluginTab; label: string; icon: React.ReactNode }> = [
    { id: 'plugin', label: t.tabs.plugin, icon: <SlidersHorizontal className="w-3.5 h-3.5" /> },
    { id: 'scope', label: t.tabs.scope, icon: <Activity className="w-3.5 h-3.5" /> },
    { id: 'patches', label: t.tabs.patches, icon: <FolderOpen className="w-3.5 h-3.5" /> },
    { id: 'source', label: t.tabs.source, icon: <Waves className="w-3.5 h-3.5" /> },
  ];

  return (
    <div className="min-h-screen bg-[#0f0e0d] text-[#edeae4] flex items-center justify-center p-3 sm:p-6">
      <input
        ref={fileInputRef}
        type="file"
        accept="audio/*"
        className="hidden"
        onChange={handleFileChange}
      />

      {/* Compact Cross-Platform VST3 Plugin Window Shell */}
      <div className="w-full max-w-[780px] rounded-lg overflow-hidden bg-[#181715] border border-[#2f2b25] shadow-[0_36px_90px_rgba(0,0,0,0.85)] flex flex-col">
        {/* Top VST3 Host Utility Bar */}
        <header className="min-h-[48px] px-3 sm:px-4 py-2 bg-[#141311] border-b border-white/[0.08] flex items-center justify-between gap-2 flex-wrap">
          {/* Left: Plugin Wordmark + Preset Browser */}
          <div className="flex items-center gap-2.5 min-w-0">
            <span className="text-sm font-bold tracking-[0.2em] text-[#edeae4] whitespace-nowrap shrink-0">
              GLÖD
            </span>

            <div className="flex items-center rounded border border-white/[0.1] bg-[#0e0d0b] overflow-hidden shrink-0">
              <button
                type="button"
                onClick={() => handleStepPreset(-1)}
                className="w-7 h-7 flex items-center justify-center text-[#9b9387] hover:text-[#edeae4] hover:bg-white/[0.05] cursor-pointer"
                aria-label="Previous preset"
              >
                <ChevronLeft className="w-3.5 h-3.5" />
              </button>
              <select
                value={activePresetId}
                onChange={(e) => {
                  const found = allPresets.find((p) => p.id === e.target.value);
                  if (found) handleLoadPreset(found);
                }}
                aria-label={t.patches.title}
                className="h-7 px-2 bg-transparent text-xs text-[#edeae4] focus:outline-none cursor-pointer max-w-[160px] truncate"
              >
                {activePresetId === '' && (
                  <option value="" className="bg-[#141311]">
                    —
                  </option>
                )}
                {allPresets.map((p) => (
                  <option key={p.id} value={p.id} className="bg-[#141311] text-[#edeae4]">
                    {p.name}
                  </option>
                ))}
              </select>
              <button
                type="button"
                onClick={() => handleStepPreset(1)}
                className="w-7 h-7 flex items-center justify-center text-[#9b9387] hover:text-[#edeae4] hover:bg-white/[0.05] cursor-pointer"
                aria-label="Next preset"
              >
                <ChevronRight className="w-3.5 h-3.5" />
              </button>
            </div>
          </div>

          {/* Right: SV/EN Switch, Bypass & Power */}
          <div className="flex items-center gap-1.5 shrink-0">
            <div
              className="flex items-center p-0.5 rounded bg-[#0e0d0b] border border-white/[0.1]"
              role="group"
              aria-label="Language"
            >
              <button
                type="button"
                onClick={() => handleSetLang('sv')}
                className={`px-2 py-0.5 text-[10px] font-mono font-semibold rounded-[3px] cursor-pointer transition-colors ${
                  lang === 'sv'
                    ? 'bg-[#d97706] text-[#121110]'
                    : 'text-[#8f877b] hover:text-[#edeae4]'
                }`}
              >
                SV
              </button>
              <button
                type="button"
                onClick={() => handleSetLang('en')}
                className={`px-2 py-0.5 text-[10px] font-mono font-semibold rounded-[3px] cursor-pointer transition-colors ${
                  lang === 'en'
                    ? 'bg-[#d97706] text-[#121110]'
                    : 'text-[#8f877b] hover:text-[#edeae4]'
                }`}
              >
                EN
              </button>
            </div>

            <button
              type="button"
              onClick={() => setBypassed((b) => !b)}
              className={`h-7 px-2.5 rounded text-[11px] font-medium border cursor-pointer transition-colors whitespace-nowrap ${
                bypassed
                  ? 'bg-[#edeae4] border-[#edeae4] text-[#121110]'
                  : 'bg-[#1e1c19] border-white/[0.1] text-[#d6d0c4] hover:border-white/[0.24]'
              }`}
            >
              {bypassed ? t.bypassActive : t.bypass}
            </button>

            <button
              type="button"
              onClick={() => setPowered((p) => !p)}
              className={`h-7 w-7 rounded flex items-center justify-center border cursor-pointer transition-colors ${
                powered
                  ? 'bg-[#262119] border-[#d97706]/60 text-[#f59e0b]'
                  : 'bg-[#0e0d0b] border-white/[0.1] text-[#6f685e] hover:text-[#edeae4]'
              }`}
              title={powered ? (warmup < 0.98 ? t.warmingUp : t.powerOn) : t.powerOff}
              aria-label={powered ? t.powerOn : t.powerOff}
            >
              <Power className="w-3.5 h-3.5" />
            </button>
          </div>
        </header>

        {/* Compact Plugin Tab Navigation Strip */}
        <nav className="px-3 sm:px-4 bg-[#171513] border-b border-white/[0.07] flex items-center gap-1 overflow-x-auto">
          {tabItems.map((item) => {
            const active = tab === item.id;
            return (
              <button
                key={item.id}
                type="button"
                onClick={() => setTab(item.id)}
                className={`h-9 px-3 text-xs font-medium flex items-center gap-1.5 border-b-2 transition-colors cursor-pointer whitespace-nowrap shrink-0 ${
                  active
                    ? 'border-[#d97706] text-[#edeae4]'
                    : 'border-transparent text-[#8f877b] hover:text-[#d6d0c4]'
                }`}
              >
                {item.icon}
                {item.label}
              </button>
            );
          })}
        </nav>

        {/* Main Plugin Viewport (Swaps cleanly per tab) */}
        <main className="bg-[#181715] flex-1">
          {tab === 'plugin' && (
            <FusionModulePanel
              lang={lang}
              params={params}
              onChange={updateParam}
              lfoPhase={lfoPhase}
              envLevel={envLevel}
              warmup={warmup}
              powered={powered}
              sourceRunning={playing}
              onCycleCvSource={handleCycleCvSource}
            />
          )}

          {tab === 'scope' && (
            <div className="p-5 sm:p-6 flex flex-col gap-5">
              <StereoScope active={playing && powered && !bypassed} lang={lang} height={260} />

              <div className="grid grid-cols-2 sm:grid-cols-4 gap-3 pt-1">
                <div className="p-3 rounded-md bg-[#121110] border border-white/[0.06]">
                  <div className="text-[10px] text-[#7c756a]">{t.scope.delay}</div>
                  <div className="text-sm font-mono tabular-nums text-[#edeae4] mt-0.5">
                    {formatParamValue('delayTime', params.delayTime, params.range)}
                  </div>
                </div>
                <div className="p-3 rounded-md bg-[#121110] border border-white/[0.06]">
                  <div className="text-[10px] text-[#7c756a]">{t.scope.lfo}</div>
                  <div className="text-sm font-mono tabular-nums text-[#edeae4] mt-0.5">
                    {formatParamValue('modFreq', params.modFreq, params.range)}
                  </div>
                </div>
                <div className="p-3 rounded-md bg-[#121110] border border-white/[0.06]">
                  <div className="text-[10px] text-[#7c756a]">{t.scope.colour}</div>
                  <div className="text-sm font-mono tabular-nums text-[#edeae4] mt-0.5">
                    {formatParamValue('colour', params.colour, params.range)}
                  </div>
                </div>
                <div className="p-3 rounded-md bg-[#121110] border border-white/[0.06]">
                  <div className="text-[10px] text-[#7c756a]">{t.scope.feedback}</div>
                  <div className="text-sm font-mono tabular-nums text-[#edeae4] mt-0.5">
                    {formatParamValue('feedback', params.feedback, params.range)}
                  </div>
                </div>
              </div>

              <div className="flex items-center justify-between text-xs text-[#8f877b] pt-2 border-t border-white/[0.06]">
                <span>{t.psuLabel}</span>
                <span className="font-mono tabular-nums text-[#edeae4]">
                  {powered ? `+35 mA / −${negRailMa} mA` : '0 mA / 0 mA'}
                </span>
              </div>
            </div>
          )}

          {tab === 'patches' && (
            <div className="p-5 sm:p-6 flex flex-col gap-4">
              <div className="flex items-center justify-between gap-2 flex-wrap">
                <div className="flex items-center gap-1 flex-wrap">
                  {(['All', 'Ensemble', 'Flanger', 'Delay', 'Overdrive', 'User'] as const).map((cat) => {
                    const active = presetFilter === cat;
                    const label =
                      cat === 'All'
                        ? lang === 'sv'
                          ? `Alla (${allPresets.length})`
                          : `All (${allPresets.length})`
                        : cat === 'User'
                        ? lang === 'sv'
                          ? 'Egna'
                          : 'User'
                        : cat;
                    return (
                      <button
                        key={cat}
                        type="button"
                        onClick={() => setPresetFilter(cat)}
                        className={`px-2.5 py-1 rounded text-[11px] font-medium cursor-pointer transition-colors whitespace-nowrap ${
                          active
                            ? 'bg-[#d97706] text-[#121110]'
                            : 'bg-[#121110] text-[#9b9387] border border-white/[0.06] hover:text-[#edeae4]'
                        }`}
                      >
                        {label}
                      </button>
                    );
                  })}
                </div>
                <button
                  type="button"
                  onClick={handleSavePreset}
                  className="h-8 px-3 rounded text-xs font-medium bg-[#1e1c19] border border-[#d97706]/55 text-[#f59e0b] hover:bg-[#d97706] hover:text-[#121110] flex items-center gap-1.5 cursor-pointer whitespace-nowrap transition-colors"
                >
                  <Save className="w-3.5 h-3.5" />
                  {t.savePatch}
                </button>
              </div>

              <div className="grid grid-cols-1 sm:grid-cols-2 gap-2 max-h-[368px] overflow-y-auto pr-1">
                {allPresets
                  .filter((p) => presetFilter === 'All' || p.category === presetFilter)
                  .map((preset) => {
                    const isActive = activePresetId === preset.id;
                    return (
                      <div
                        key={preset.id}
                        className={`flex items-start justify-between gap-2 p-3 rounded-md border transition-colors ${
                          isActive
                            ? 'bg-[#26221c] border-[#d97706]/70'
                            : 'bg-[#121110] border-white/[0.06] hover:border-white/[0.16]'
                        }`}
                      >
                        <button
                          type="button"
                          onClick={() => {
                            handleLoadPreset(preset);
                            setTab('plugin');
                          }}
                          className="flex-1 text-left cursor-pointer min-w-0"
                        >
                          <div className="flex items-center gap-2">
                            <span className="text-xs font-semibold text-[#edeae4] truncate">
                              {preset.name}
                            </span>
                            <span className="text-[10px] text-[#7c756a] shrink-0">
                              {preset.category}
                            </span>
                          </div>
                          <p className="text-[11px] text-[#8f877b] mt-1 leading-snug">
                            {preset.description}
                          </p>
                        </button>

                        {preset.isUser && (
                          <button
                            type="button"
                            onClick={() => handleDeleteUserPreset(preset.id)}
                            className="p-1 text-[#7c756a] hover:text-[#ef4444] cursor-pointer shrink-0"
                            title={t.deletePatch}
                          >
                            <Trash2 className="w-3.5 h-3.5" />
                          </button>
                        )}
                      </div>
                    );
                  })}
              </div>
            </div>
          )}

          {tab === 'source' && (
            <div className="p-5 sm:p-6 flex flex-col gap-5">
              <div>
                <h2 className="text-xs font-semibold tracking-[0.06em] text-[#a69f93] mb-3">
                  {t.source.title}
                </h2>
                <div className="grid grid-cols-2 sm:grid-cols-3 gap-2">
                  {SOURCE_IDS.map((id) => {
                    const active = source === id;
                    const item = t.source.items[id];
                    return (
                      <button
                        key={id}
                        type="button"
                        onClick={() => void handleSelectSource(id)}
                        className={`p-3 rounded-md text-left border transition-colors cursor-pointer ${
                          active
                            ? 'bg-[#26221d] border-[#d97706]/75 text-[#edeae4]'
                            : 'bg-[#121110] border-white/[0.06] text-[#a69f93] hover:border-white/[0.16] hover:text-[#edeae4]'
                        }`}
                      >
                        <div className="text-xs font-semibold flex items-center gap-1.5">
                          {id === 'mic' && <Mic className="w-3.5 h-3.5 shrink-0" />}
                          {id === 'file' && <Upload className="w-3.5 h-3.5 shrink-0" />}
                          <span className="truncate">{item.label}</span>
                        </div>
                        <div className="text-[11px] text-[#7c756a] mt-1 leading-snug">
                          {id === 'file' && loadedFileName ? `${t.source.activeFile}: ${loadedFileName}` : item.hint}
                        </div>
                      </button>
                    );
                  })}
                </div>
              </div>

              <div className="h-px bg-white/[0.06]" />

              <div className="grid grid-cols-1 sm:grid-cols-2 gap-4">
                <div>
                  <label
                    htmlFor="cv-select"
                    className="block text-xs font-medium text-[#a69f93] mb-1.5"
                  >
                    {t.source.cvSource}
                  </label>
                  <select
                    id="cv-select"
                    value={params.cvSource}
                    onChange={(e) => updateParam('cvSource', e.target.value as CvSourceType)}
                    className="w-full h-9 px-3 rounded-md bg-[#121110] border border-white/[0.1] text-xs text-[#edeae4] focus:outline-none focus:border-[#d97706]"
                  >
                    {CV_IDS.map((id) => (
                      <option key={id} value={id} className="bg-[#121110]">
                        {t.source.cvItems[id]}
                      </option>
                    ))}
                  </select>
                </div>

                <div className="flex items-center justify-between gap-3 p-3 rounded-md bg-[#121110] border border-white/[0.06]">
                  <div>
                    <div className="text-xs font-medium text-[#edeae4]">{t.source.phaseTitle}</div>
                    <div className="text-[11px] text-[#7c756a]">{t.source.phaseDesc}</div>
                  </div>
                  <button
                    type="button"
                    onClick={() => updateParam('vintagePhaseInvert', !params.vintagePhaseInvert)}
                    className={`px-3 py-1.5 rounded text-xs font-medium border cursor-pointer transition-colors whitespace-nowrap shrink-0 ${
                      params.vintagePhaseInvert
                        ? 'bg-[#d97706]/20 border-[#d97706]/60 text-[#f59e0b]'
                        : 'bg-[#181715] border-white/[0.1] text-[#8f877b]'
                    }`}
                  >
                    {params.vintagePhaseInvert ? t.source.on : t.source.off}
                  </button>
                </div>
              </div>

              <div className="h-px bg-white/[0.06]" />

              <div>
                <div className="flex items-center justify-between mb-2">
                  <span className="text-xs font-medium text-[#a69f93]">{t.source.audition}</span>
                  <span className="text-[10px] font-mono text-[#7c756a]">A2 – A3</span>
                </div>
                <div className="grid grid-cols-11 gap-1.5">
                  {KEYBOARD_NOTES.map((n, idx) => (
                    <button
                      key={`${n.label}-${idx}`}
                      type="button"
                      onPointerDown={() => fusionEngine.triggerOneShot(n.freq)}
                      className={`h-14 rounded-sm border text-[10px] font-mono flex items-end justify-center pb-1.5 cursor-pointer transition-transform active:translate-y-0.5 ${
                        n.sharp
                          ? 'bg-[#201d19] border-white/[0.1] text-[#9b9387] hover:bg-[#2b2722]'
                          : 'bg-[#ded9ce] border-[#121110] text-[#181614] font-semibold hover:bg-white'
                      }`}
                    >
                      {n.label}
                    </button>
                  ))}
                </div>
              </div>
            </div>
          )}
        </main>

        {/* Always-Available VST3 Footer Transport & Output Strip */}
        <footer className="min-h-[48px] px-3 sm:px-4 py-2 bg-[#141311] border-t border-white/[0.08] flex items-center justify-between gap-4 flex-wrap">
          <div className="flex items-center gap-2.5">
            <button
              type="button"
              onClick={handleTogglePlay}
              className={`h-8 px-3.5 rounded text-xs font-semibold flex items-center gap-1.5 transition-colors cursor-pointer whitespace-nowrap ${
                playing
                  ? 'bg-[#d97706] text-[#121110] hover:bg-[#f59e0b]'
                  : 'bg-[#edeae4] text-[#121110] hover:bg-white'
              }`}
            >
              {playing ? <Pause className="w-3.5 h-3.5 fill-current" /> : <Play className="w-3.5 h-3.5 fill-current" />}
              {playing ? t.stopAudio : t.startAudio}
            </button>

            <button
              type="button"
              onClick={() => {
                setParams({ ...DEFAULT_FUSION_PARAMS });
                setActivePresetId('vintage-ensemble');
                notify(t.patches.resetMsg);
              }}
              className="h-8 px-2.5 rounded text-xs border border-white/[0.1] bg-[#1e1c19] text-[#a69f93] hover:text-[#edeae4] flex items-center gap-1 cursor-pointer whitespace-nowrap"
            >
              <RotateCcw className="w-3 h-3" />
              {t.reset}
            </button>

            <button
              type="button"
              onClick={async () => {
                try {
                  await downloadGlodZip();
                  notify(lang === 'sv' ? 'ZIP-fil nedladdad!' : 'ZIP downloaded!');
                } catch {
                  notify(lang === 'sv' ? 'Kunde inte skapa ZIP.' : 'Could not create ZIP.');
                }
              }}
              className="h-8 px-2.5 rounded text-xs border border-[#d97706]/45 bg-[#211c15] text-[#f59e0b] hover:bg-[#d97706] hover:text-[#121110] flex items-center gap-1 transition-colors cursor-pointer whitespace-nowrap"
              title={lang === 'sv' ? 'Ladda ner ren ZIP för GitHub' : 'Download clean ZIP for GitHub'}
            >
              <Download className="w-3 h-3" />
              ZIP
            </button>

            {statusMessage && (
              <span className="text-[11px] font-mono text-[#f59e0b] truncate max-w-[200px]">
                {statusMessage}
              </span>
            )}
          </div>

          <div className="flex items-center gap-2.5 ml-auto">
            <Volume2 className="w-3.5 h-3.5 text-[#a69f93]" />
            <span className="text-[11px] text-[#a69f93]">{t.outputLevel}</span>
            <input
              type="range"
              min={0}
              max={1}
              step={0.01}
              value={masterVol}
              onChange={(e) => setMasterVol(Number(e.target.value))}
              className="w-24 studio-slider"
              aria-label={t.outputLevel}
            />
            <span className="text-[11px] font-mono tabular-nums text-[#edeae4] w-9 text-right">
              {Math.round(masterVol * 100)}%
            </span>
          </div>
        </footer>
      </div>
    </div>
  );
}
