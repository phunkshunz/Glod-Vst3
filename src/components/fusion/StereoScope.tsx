import React, { useEffect, useRef, useState } from 'react';
import { fusionEngine } from '../../fusion/fusionEngine';
import { Lang, TEXT } from '../../fusion/i18n';

type ScopeMode = 'wave' | 'stereo';

export const StereoScope: React.FC<{ active: boolean; lang: Lang; height?: number }> = ({
  active,
  lang,
  height = 240,
}) => {
  const t = TEXT[lang].scope;
  const [mode, setMode] = useState<ScopeMode>('stereo');
  const canvasRef = useRef<HTMLCanvasElement | null>(null);

  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;
    const ctx = canvas.getContext('2d');
    if (!ctx) return;

    let rafId = 0;

    const render = () => {
      const w = canvas.width;
      const h = canvas.height;
      const { left, right } = fusionEngine.getScopeData();

      ctx.fillStyle = mode === 'stereo' ? 'rgba(14, 13, 11, 0.26)' : 'rgba(14, 13, 11, 0.85)';
      ctx.fillRect(0, 0, w, h);

      ctx.strokeStyle = 'rgba(237, 234, 228, 0.07)';
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(w / 2, 0);
      ctx.lineTo(w / 2, h);
      ctx.moveTo(0, h / 2);
      ctx.lineTo(w, h / 2);
      if (mode === 'stereo') {
        ctx.moveTo(0, h);
        ctx.lineTo(w, 0);
        ctx.moveTo(0, 0);
        ctx.lineTo(w, h);
      }
      ctx.stroke();

      if (mode === 'wave') {
        ctx.strokeStyle = 'rgba(217, 119, 6, 0.72)';
        ctx.lineWidth = 1.6;
        ctx.beginPath();
        const step = left.length / w;
        for (let x = 0; x < w; x++) {
          const idx = Math.floor(x * step);
          const y = h / 2 - right[idx] * (h * 0.43);
          if (x === 0) ctx.moveTo(x, y);
          else ctx.lineTo(x, y);
        }
        ctx.stroke();

        ctx.strokeStyle = 'rgba(237, 234, 228, 0.94)';
        ctx.lineWidth = 1.8;
        ctx.beginPath();
        for (let x = 0; x < w; x++) {
          const idx = Math.floor(x * step);
          const y = h / 2 - left[idx] * (h * 0.43);
          if (x === 0) ctx.moveTo(x, y);
          else ctx.lineTo(x, y);
        }
        ctx.stroke();
      } else {
        ctx.strokeStyle = active ? 'rgba(245, 158, 11, 0.9)' : 'rgba(166, 159, 147, 0.4)';
        ctx.lineWidth = 1.6;
        ctx.beginPath();
        const len = Math.min(left.length, right.length);
        for (let i = 0; i < len; i++) {
          const l = left[i];
          const r = right[i];
          const side = (l - r) * 0.68;
          const mid = (l + r) * 0.68;
          const px = w / 2 + side * (w * 0.44);
          const py = h / 2 - mid * (h * 0.44);
          if (i === 0) ctx.moveTo(px, py);
          else ctx.lineTo(px, py);
        }
        ctx.stroke();
      }

      rafId = window.requestAnimationFrame(render);
    };

    rafId = window.requestAnimationFrame(render);
    return () => window.cancelAnimationFrame(rafId);
  }, [active, mode]);

  return (
    <div className="flex flex-col gap-3">
      <div className="flex items-center justify-between">
        <span className="text-xs font-medium text-[#edeae4]">{t.title}</span>
        <div className="flex items-center gap-0.5 p-0.5 bg-[#0e0d0b] rounded-md border border-white/[0.08]">
          <button
            type="button"
            onClick={() => setMode('stereo')}
            className={`px-2.5 py-1 text-[11px] rounded transition-colors cursor-pointer whitespace-nowrap ${
              mode === 'stereo'
                ? 'bg-[#2a2620] text-[#edeae4] font-medium'
                : 'text-[#8f877b] hover:text-[#edeae4]'
            }`}
          >
            {t.stereo}
          </button>
          <button
            type="button"
            onClick={() => setMode('wave')}
            className={`px-2.5 py-1 text-[11px] rounded transition-colors cursor-pointer whitespace-nowrap ${
              mode === 'wave'
                ? 'bg-[#2a2620] text-[#edeae4] font-medium'
                : 'text-[#8f877b] hover:text-[#edeae4]'
            }`}
          >
            {t.wave}
          </button>
        </div>
      </div>

      <div className="relative rounded-md overflow-hidden border border-white/[0.08] bg-[#0e0d0b]">
        <canvas
          ref={canvasRef}
          width={640}
          height={height}
          className="w-full block"
          style={{ height }}
        />
        <div className="absolute bottom-2 left-3 right-3 flex items-center justify-between text-[10px] font-mono text-[#8f877b] pointer-events-none">
          {mode === 'stereo' ? (
            <>
              <span>L − R</span>
              <span>{t.midHint}</span>
            </>
          ) : (
            <>
              <span className="text-[#edeae4]">L (+)</span>
              <span className="text-[#f59e0b]">R (−)</span>
            </>
          )}
        </div>
      </div>
    </div>
  );
};
