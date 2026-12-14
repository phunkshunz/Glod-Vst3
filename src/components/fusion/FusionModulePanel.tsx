import React from 'react';
import { Lang, TEXT } from '../../fusion/i18n';
import { FusionParams, formatParamValue } from '../../fusion/types';
import { EurorackKnob } from './EurorackKnob';
import { PatchJack } from './PatchJack';
import { ToggleSwitch } from './ToggleSwitch';
import { VacuumTube } from './VacuumTube';

interface FusionModulePanelProps {
  lang: Lang;
  params: FusionParams;
  onChange: <K extends keyof FusionParams>(key: K, value: FusionParams[K]) => void;
  lfoPhase: number;
  envLevel: number;
  warmup: number;
  powered: boolean;
  sourceRunning: boolean;
  onCycleCvSource: () => void;
}

const BrassScrew: React.FC = () => (
  <div
    className="w-3 h-3 rounded-full bg-gradient-to-br from-[#e2c388] via-[#a37d41] to-[#4f3a1c] border border-[#241b0d] flex items-center justify-center shadow-sm"
    aria-hidden="true"
  >
    <div className="w-2 h-[1.4px] bg-[#2a1f10]/80 rounded-full rotate-[32deg]" />
  </div>
);

export const FusionModulePanel: React.FC<FusionModulePanelProps> = ({
  lang,
  params,
  onChange,
  lfoPhase,
  envLevel,
  warmup,
  powered,
  sourceRunning,
  onCycleCvSource,
}) => {
  const t = TEXT[lang].panel;
  const cvLabels = TEXT[lang].source.cvItems;
  const lfoIntensity = powered
    ? 0.2 + (Math.sin(lfoPhase * Math.PI * 2) * 0.5 + 0.5) * 0.8 * warmup
    : 0;

  return (
    <div className="w-full flex overflow-hidden">
      {/* Left Walnut Wood Side Cheek */}
      <div className="w-3.5 sm:w-4 walnut-cheek border-r border-black/45 shrink-0" aria-hidden="true" />

      {/* Warm Bead-Blasted Pewter Main Chassis */}
      <div className="flex-1 glod-panel text-[#1c1a17] flex flex-col">
        {/* Top Row: Brand & Horizontal Tube Chamber */}
        <div className="px-5 pt-4 pb-3 flex items-center justify-between gap-4 border-b border-[#1c1a17]/15">
          <div className="flex items-center gap-3">
            <BrassScrew />
            <div>
              <h1 className="text-[19px] font-bold tracking-[0.22em] text-[#181614] leading-none">
                GLÖD
              </h1>
              <div className="text-[10px] font-mono tracking-[0.12em] text-[#5e564a] mt-1">
                {t.subtitle}
              </div>
            </div>
          </div>

          <div className="flex items-center gap-4">
            <div className="flex flex-col items-end gap-0.5">
              <span className="text-[9px] font-mono tracking-[0.1em] text-[#635b4f]">
                {t.bbdStage}
              </span>
              <ToggleSwitch
                value={params.range}
                onChange={(next) => onChange('range', next)}
              />
            </div>
            <BrassScrew />
          </div>
        </div>

        {/* Horizontal Brass-Framed Recessed Tube Chamber */}
        <div className="px-5 py-3.5 border-b border-[#1c1a17]/15">
          <VacuumTube
            warmup={warmup}
            overdrive={params.overdrive}
            envLevel={envLevel}
            powered={powered}
          />
          <div className="mt-2 flex items-center justify-between text-[10px] font-mono text-[#5b5449]">
            <span>{t.tubeCaption}</span>
            <span className="flex items-center gap-1.5">
              <span
                className="inline-block w-2 h-2 rounded-full border border-[#3a2810] transition-shadow duration-75"
                style={{
                  backgroundColor: powered
                    ? `rgba(245, 158, 11, ${0.3 + lfoIntensity * 0.7})`
                    : '#3d372f',
                  boxShadow:
                    powered && lfoIntensity > 0.35
                      ? `0 0 ${4 + lfoIntensity * 8}px rgba(245, 158, 11, ${lfoIntensity * 0.85})`
                      : 'none',
                }}
              />
              {t.lfoPulse}
            </span>
          </div>
        </div>

        {/* Control Matrix: 2 clean rows × 4 machined knurled knobs */}
        <div className="px-4 sm:px-6 py-4 flex flex-col gap-5">
          <div>
            <div className="text-[9px] font-mono font-semibold tracking-[0.14em] text-[#665d50] mb-2.5 px-1">
              {t.secDelay}
            </div>
            <div className="grid grid-cols-2 sm:grid-cols-4 gap-y-4 gap-x-2 justify-items-center">
              <EurorackKnob
                label={t.time}
                sublabel={params.range === 'short' ? t.maxShort : t.maxLong}
                value={params.delayTime}
                defaultValue={0.42}
                onChange={(v) => onChange('delayTime', v)}
                size={64}
                accent="copper"
                formattedValue={formatParamValue('delayTime', params.delayTime, params.range)}
              />
              <EurorackKnob
                label={t.feedback}
                sublabel={t.selfOsc}
                value={params.feedback}
                defaultValue={0.32}
                onChange={(v) => onChange('feedback', v)}
                size={64}
                accent="copper"
                formattedValue={formatParamValue('feedback', params.feedback, params.range)}
              />
              <EurorackKnob
                label={t.drive}
                sublabel={t.dualPot}
                value={params.overdrive}
                defaultValue={0.34}
                onChange={(v) => onChange('overdrive', v)}
                size={64}
                accent="copper"
                formattedValue={formatParamValue('overdrive', params.overdrive, params.range)}
              />
              <EurorackKnob
                label={t.colour}
                sublabel={t.lowpass}
                value={params.colour}
                defaultValue={0.58}
                onChange={(v) => onChange('colour', v)}
                size={64}
                accent="ink"
                formattedValue={formatParamValue('colour', params.colour, params.range)}
              />
            </div>
          </div>

          <div className="h-px bg-[#1c1a17]/15" />

          <div>
            <div className="text-[9px] font-mono font-semibold tracking-[0.14em] text-[#665d50] mb-2.5 px-1">
              {t.secMod}
            </div>
            <div className="grid grid-cols-2 sm:grid-cols-4 gap-y-4 gap-x-2 justify-items-center">
              <EurorackKnob
                label={t.input}
                sublabel={t.maxVpp}
                value={params.inLevel}
                defaultValue={0.68}
                onChange={(v) => onChange('inLevel', v)}
                size={64}
                accent="ink"
                formattedValue={formatParamValue('inLevel', params.inLevel, params.range)}
              />
              <EurorackKnob
                label={t.lfoRate}
                sublabel="0.1–30 Hz"
                value={params.modFreq}
                defaultValue={0.28}
                onChange={(v) => onChange('modFreq', v)}
                size={64}
                accent="ink"
                formattedValue={formatParamValue('modFreq', params.modFreq, params.range)}
              />
              <EurorackKnob
                label={t.modDepth}
                sublabel={t.cvAtten}
                value={params.cvLevel}
                defaultValue={0.62}
                onChange={(v) => onChange('cvLevel', v)}
                size={64}
                accent="ink"
                formattedValue={formatParamValue('cvLevel', params.cvLevel, params.range)}
              />
              <EurorackKnob
                label={t.mix}
                sublabel={t.dryWet}
                value={params.dryWet}
                defaultValue={0.52}
                onChange={(v) => onChange('dryWet', v)}
                size={64}
                accent="copper"
                formattedValue={formatParamValue('dryWet', params.dryWet, params.range)}
              />
            </div>
          </div>
        </div>

        {/* Bottom Brass Patch Strip */}
        <div className="mt-auto px-5 py-3 bg-[#c3bcb0]/60 border-t border-[#1c1a17]/15 flex items-center justify-between gap-4 flex-wrap">
          <div className="flex items-center gap-3">
            <BrassScrew />
            <div className="flex items-center gap-4">
              <PatchJack
                label={t.jackIn}
                plugged={sourceRunning}
                plugColor="#b91c1c"
                title={t.jackInTitle}
              />
              <PatchJack
                label={t.jackCv}
                plugged={params.cvLevel > 0.02}
                plugColor="#d97706"
                onClick={onCycleCvSource}
                title={`${cvLabels[params.cvSource]} — ${t.jackCvTitle}`}
              />
            </div>
          </div>

          <span className="hidden sm:inline text-[9px] font-mono tracking-[0.14em] text-[#5e564a]">
            {t.moduleCode}
          </span>

          <div className="flex items-center gap-3">
            <div className="flex items-center gap-4">
              <PatchJack
                label={t.jackOutL}
                plugged={powered}
                plugColor="#2c2824"
                title={t.jackOutLTitle}
              />
              <PatchJack
                label={t.jackOutR}
                plugged={powered}
                plugColor="#2c2824"
                title={params.vintagePhaseInvert ? t.jackOutRTitleInv : t.jackOutRTitleNorm}
              />
            </div>
            <BrassScrew />
          </div>
        </div>
      </div>

      {/* Right Walnut Wood Side Cheek */}
      <div className="w-3.5 sm:w-4 walnut-cheek border-l border-black/45 shrink-0" aria-hidden="true" />
    </div>
  );
};
