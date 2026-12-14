import React from 'react';

interface PatchJackProps {
  label: string;
  plugged?: boolean;
  plugColor?: string;
  onClick?: () => void;
  title?: string;
}

export const PatchJack: React.FC<PatchJackProps> = ({
  label,
  plugged = false,
  plugColor = '#b45309',
  onClick,
  title,
}) => {
  return (
    <div className="flex flex-col items-center gap-1.5 select-none">
      <button
        type="button"
        onClick={onClick}
        title={title}
        className={`relative w-9 h-9 flex items-center justify-center rounded-full focus:outline-none focus-visible:ring-2 focus-visible:ring-[#b45309]/70 ${
          onClick ? 'cursor-pointer' : 'cursor-default'
        }`}
      >
        <svg width="34" height="34" viewBox="0 0 34 34">
          <defs>
            <linearGradient id={`brass-jack-${label}`} x1="0%" y1="0%" x2="100%" y2="100%">
              <stop offset="0%" stopColor="#e2c388" />
              <stop offset="52%" stopColor="#a88346" />
              <stop offset="100%" stopColor="#5e4722" />
            </linearGradient>
          </defs>
          {/* Round knurled brass bushing */}
          <circle
            cx="17"
            cy="17"
            r="14"
            fill={`url(#brass-jack-${label})`}
            stroke="#2a2216"
            strokeWidth="1.2"
          />
          <circle cx="17" cy="17" r="9.5" fill="#1e1c19" stroke="#f0dfb8" strokeWidth="0.8" />
          <circle cx="17" cy="17" r="5.6" fill="#090807" />

          {plugged && (
            <g>
              <circle cx="17" cy="17" r="9.2" fill={plugColor} stroke="#171411" strokeWidth="1.3" />
              <circle cx="17" cy="17" r="3.2" fill="#171411" />
            </g>
          )}
        </svg>
      </button>

      {/* Dark Engraved Nameplate Badge */}
      <span className="px-1.5 py-0.5 rounded-[2px] bg-[#1c1a17] text-[#edeae4] text-[9px] font-mono font-semibold tracking-[0.08em] whitespace-nowrap">
        {label}
      </span>
    </div>
  );
};
