import React, { useCallback, useRef, useState } from 'react';

interface EurorackKnobProps {
  label: string;
  sublabel?: string;
  value: number; // 0..1
  onChange: (value: number) => void;
  defaultValue?: number;
  size?: number;
  formattedValue?: string;
  accent?: 'copper' | 'ink';
}

export const EurorackKnob: React.FC<EurorackKnobProps> = ({
  label,
  sublabel,
  value,
  onChange,
  defaultValue = 0.5,
  size = 68,
  formattedValue,
  accent = 'copper',
}) => {
  const [dragging, setDragging] = useState(false);
  const [hovered, setHovered] = useState(false);
  const dragStartY = useRef(0);
  const dragStartVal = useRef(0);

  const angleDeg = -135 + value * 270;

  const handlePointerDown = useCallback(
    (e: React.PointerEvent<HTMLDivElement>) => {
      e.preventDefault();
      (e.currentTarget as HTMLElement).setPointerCapture(e.pointerId);
      setDragging(true);
      dragStartY.current = e.clientY;
      dragStartVal.current = value;
    },
    [value]
  );

  const handlePointerMove = useCallback(
    (e: React.PointerEvent<HTMLDivElement>) => {
      if (!dragging) return;
      const dy = dragStartY.current - e.clientY;
      const sensitivity = e.shiftKey ? 520 : 175;
      onChange(Math.max(0, Math.min(1, dragStartVal.current + dy / sensitivity)));
    },
    [dragging, onChange]
  );

  const handlePointerUp = useCallback((e: React.PointerEvent<HTMLDivElement>) => {
    setDragging(false);
    try {
      (e.currentTarget as HTMLElement).releasePointerCapture(e.pointerId);
    } catch {
      // ignore
    }
  }, []);

  const handleWheel = useCallback(
    (e: React.WheelEvent<HTMLDivElement>) => {
      e.preventDefault();
      const step = e.shiftKey ? 0.008 : 0.03;
      onChange(Math.max(0, Math.min(1, value + (e.deltaY < 0 ? step : -step))));
    },
    [onChange, value]
  );

  const handleKeyDown = useCallback(
    (e: React.KeyboardEvent<HTMLDivElement>) => {
      const step = e.shiftKey ? 0.01 : 0.04;
      if (e.key === 'ArrowUp' || e.key === 'ArrowRight') {
        e.preventDefault();
        onChange(Math.min(1, value + step));
      } else if (e.key === 'ArrowDown' || e.key === 'ArrowLeft') {
        e.preventDefault();
        onChange(Math.max(0, value - step));
      }
    },
    [onChange, value]
  );

  const svgDim = size * 1.28;
  const cx = svgDim / 2;
  const cy = svgDim / 2;
  const rOuter = size * 0.42;
  const rTop = size * 0.31;

  // Radial precision dots (Nordic industrial scale)
  const dots = Array.from({ length: 11 }, (_, i) => {
    const a = -135 + i * 27;
    const rad = ((a - 90) * Math.PI) / 180;
    const r = size * 0.56;
    return {
      x: cx + Math.cos(rad) * r,
      y: cy + Math.sin(rad) * r,
      active: i / 10 <= value + 0.03,
      major: i === 0 || i === 5 || i === 10,
    };
  });

  // Fine knurled ridges around cylindrical skirt
  const ridges = Array.from({ length: 24 }, (_, i) => {
    const a = (i / 24) * Math.PI * 2;
    return {
      x1: cx + Math.cos(a) * (rOuter - 1.5),
      y1: cy + Math.sin(a) * (rOuter - 1.5),
      x2: cx + Math.cos(a) * (rOuter + 1.1),
      y2: cy + Math.sin(a) * (rOuter + 1.1),
    };
  });

  const indicatorColor = accent === 'copper' ? '#d97706' : '#f5f2eb';

  return (
    <div
      className="relative flex flex-col items-center select-none"
      onMouseEnter={() => setHovered(true)}
      onMouseLeave={() => setHovered(false)}
    >
      {/* Interactive Machined Cylindrical Knob */}
      <div
        role="slider"
        tabIndex={0}
        aria-label={label}
        aria-valuemin={0}
        aria-valuemax={100}
        aria-valuenow={Math.round(value * 100)}
        onPointerDown={handlePointerDown}
        onPointerMove={handlePointerMove}
        onPointerUp={handlePointerUp}
        onPointerCancel={handlePointerUp}
        onDoubleClick={() => onChange(defaultValue)}
        onWheel={handleWheel}
        onKeyDown={handleKeyDown}
        className="relative cursor-ns-resize focus:outline-none focus-visible:ring-2 focus-visible:ring-[#b45309]/70 rounded-full"
        style={{ width: svgDim, height: svgDim }}
      >
        <svg width={svgDim} height={svgDim} viewBox={`0 0 ${svgDim} ${svgDim}`} className="overflow-visible">
          <defs>
            <linearGradient id={`skirt-${label}`} x1="0%" y1="0%" x2="100%" y2="100%">
              <stop offset="0%" stopColor="#3c3a36" />
              <stop offset="50%" stopColor="#22201d" />
              <stop offset="100%" stopColor="#121110" />
            </linearGradient>
            <radialGradient id={`cap-${label}`} cx="36%" cy="32%" r="70%">
              <stop offset="0%" stopColor={accent === 'copper' ? '#4a4338' : '#3a3834'} />
              <stop offset="68%" stopColor="#201e1c" />
              <stop offset="100%" stopColor="#141312" />
            </radialGradient>
            <filter id={`sh-${label}`} x="-40%" y="-40%" width="180%" height="180%">
              <feDropShadow dx="0" dy="5" stdDeviation="4" floodColor="#1c1914" floodOpacity="0.45" />
            </filter>
          </defs>

          {/* Scale Dots on Warm Pewter Faceplate */}
          {dots.map((d, i) => (
            <circle
              key={i}
              cx={d.x}
              cy={d.y}
              r={d.major ? 2.1 : 1.4}
              fill={d.active ? '#9a4508' : 'rgba(28, 25, 22, 0.34)'}
            />
          ))}

          {/* Rotating Cylindrical Knurled Knob */}
          <g transform={`rotate(${angleDeg} ${cx} ${cy})`} filter={`url(#sh-${label})`}>
            {/* Subtle base flange ring */}
            <circle cx={cx} cy={cy} r={rOuter + 1.8} fill="#181614" />
            {/* Knurled ridge marks */}
            {ridges.map((r, i) => (
              <line
                key={i}
                x1={r.x1}
                y1={r.y1}
                x2={r.x2}
                y2={r.y2}
                stroke="#524e48"
                strokeWidth="1.4"
                strokeLinecap="round"
              />
            ))}
            {/* Cylindrical Body */}
            <circle
              cx={cx}
              cy={cy}
              r={rOuter - 1}
              fill={`url(#skirt-${label})`}
              stroke="rgba(255,248,232,0.18)"
              strokeWidth="0.9"
            />
            {/* Chamfered Brass Trim Ring */}
            <circle
              cx={cx}
              cy={cy}
              r={rTop + 1.6}
              fill="none"
              stroke={accent === 'copper' ? 'rgba(217,155,72,0.52)' : 'rgba(214,209,198,0.28)'}
              strokeWidth="1"
            />
            {/* Flat Top Face */}
            <circle cx={cx} cy={cy} r={rTop} fill={`url(#cap-${label})`} />
            {/* Pointer Groove */}
            <line
              x1={cx}
              y1={cy - rTop * 0.25}
              x2={cx}
              y2={cy - rOuter + 2.5}
              stroke={indicatorColor}
              strokeWidth="2.8"
              strokeLinecap="round"
            />
          </g>
        </svg>
      </div>

      {/* Engraved Label Below Knob */}
      <div className="text-center -mt-0.5 leading-tight">
        <div className="text-[11px] font-bold tracking-[0.08em] text-[#1c1a17] whitespace-nowrap">
          {label}
        </div>
        {sublabel && (
          <div className="text-[9px] font-mono text-[#575249] whitespace-nowrap">
            {sublabel}
          </div>
        )}
      </div>

      {/* Readout Tooltip on Hover / Drag */}
      <div
        className={`absolute -top-5 left-1/2 -translate-x-1/2 px-1.5 py-0.5 rounded bg-[#181614] border border-[#3a3630] text-[10px] font-mono tabular-nums text-[#f59e0b] whitespace-nowrap pointer-events-none transition-opacity duration-150 z-30 shadow-md ${
          dragging || hovered ? 'opacity-100' : 'opacity-0'
        }`}
      >
        {formattedValue ?? `${Math.round(value * 100)}%`}
      </div>
    </div>
  );
};
