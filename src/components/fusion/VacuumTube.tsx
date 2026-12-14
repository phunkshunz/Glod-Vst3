import React from 'react';

interface VacuumTubeProps {
  warmup: number;
  overdrive: number;
  envLevel: number;
  powered: boolean;
}

export const VacuumTube: React.FC<VacuumTubeProps> = ({
  warmup,
  overdrive,
  envLevel,
  powered,
}) => {
  const baseGlow = powered ? warmup * (0.36 + overdrive * 0.44) : 0;
  const dynamicGlow = powered ? Math.min(1, baseGlow + envLevel * (0.2 + overdrive * 0.36)) : 0;
  const coreOpacity = powered ? Math.min(1, warmup * (0.55 + overdrive * 0.45 + envLevel * 0.25)) : 0;

  return (
    <div className="relative w-full h-[92px] rounded-md bg-[#0e0c0a] border-[2px] border-[#8b6f45]/75 tube-cage-recess overflow-hidden flex items-center justify-center">
      {/* Warm ember wash radiating across the recessed steel chamber */}
      <div
        className="absolute inset-0 pointer-events-none transition-opacity duration-150"
        style={{
          opacity: dynamicGlow,
          background:
            'radial-gradient(ellipse 64% 92% at 50% 54%, rgba(245, 130, 32, 0.62) 0%, rgba(190, 68, 12, 0.28) 52%, transparent 86%)',
        }}
      />

      {/* Horizontal Mounted Vacuum Tube (completely distinct silhouette!) */}
      <svg
        viewBox="0 0 260 80"
        className="relative z-10 w-full h-full select-none"
        aria-label="Horisontellt vakuumrör"
      >
        <defs>
          <linearGradient id="htube-glass" x1="0%" y1="0%" x2="0%" y2="100%">
            <stop offset="0%" stopColor="rgba(255,250,240,0.22)" />
            <stop offset="22%" stopColor="rgba(255,250,240,0.04)" />
            <stop offset="55%" stopColor="rgba(0,0,0,0.06)" />
            <stop offset="100%" stopColor="rgba(255,235,200,0.18)" />
          </linearGradient>

          <linearGradient id="htube-getter" x1="0%" y1="0%" x2="100%" y2="0%">
            <stop offset="0%" stopColor="#1a1816" stopOpacity="0" />
            <stop offset="62%" stopColor="#58544e" stopOpacity="0.65" />
            <stop offset="100%" stopColor="#9e9990" stopOpacity="0.88" />
          </linearGradient>

          <radialGradient id="htube-ember" cx="50%" cy="50%" r="50%">
            <stop offset="0%" stopColor="#fff6d6" />
            <stop offset="38%" stopColor="#ff9a2e" />
            <stop offset="72%" stopColor="#d9480f" stopOpacity="0.6" />
            <stop offset="100%" stopColor="#7c1d00" stopOpacity="0" />
          </radialGradient>

          <filter id="htube-blur" x="-40%" y="-60%" width="180%" height="220%">
            <feGaussianBlur stdDeviation="6" />
          </filter>
        </defs>

        {/* Left Ceramic Socket Block */}
        <rect x="26" y="18" width="24" height="44" rx="3" fill="#2c2824" stroke="#5c5346" strokeWidth="1" />
        {/* Brass Contact Pins Entering Socket */}
        <g stroke="#c49354" strokeWidth="2.2" strokeLinecap="round">
          <line x1="48" y1="26" x2="72" y2="26" />
          <line x1="48" y1="35" x2="72" y2="35" />
          <line x1="48" y1="45" x2="72" y2="45" />
          <line x1="48" y1="54" x2="72" y2="54" />
        </g>

        {/* Horizontal Glass Tube Envelope */}
        <path
          d="M 60 15 L 194 15 Q 222 15 228 32 L 234 36 Q 238 40 234 44 L 228 48 Q 222 65 194 65 L 60 65 Q 52 65 52 40 Q 52 15 60 15 Z"
          fill="rgba(22,19,16,0.72)"
          stroke="rgba(230,222,208,0.34)"
          strokeWidth="1.2"
        />

        {/* Metallic Getter Flash at Right Dome */}
        <path
          d="M 182 16 L 194 16 Q 221 16 227 33 L 232 37 Q 235 40 232 43 L 227 47 Q 221 64 194 64 L 182 64 Z"
          fill="url(#htube-getter)"
        />

        {/* Internal Mica Plates */}
        <ellipse cx="90" cy="40" rx="4" ry="20" fill="#474139" stroke="#6c6255" strokeWidth="0.8" />
        <ellipse cx="176" cy="40" rx="4" ry="20" fill="#474139" stroke="#6c6255" strokeWidth="0.8" />

        {/* Twin Horizontal Anode Plates */}
        <rect x="96" y="24" width="74" height="12" rx="2" fill="#2c2a27" stroke="#5c564d" strokeWidth="0.8" />
        <rect x="96" y="44" width="74" height="12" rx="2" fill="#242220" stroke="#5c564d" strokeWidth="0.8" />

        {/* Glowing Horizontal Filament Core */}
        <g style={{ opacity: coreOpacity }} className={powered ? 'ember-breathe' : ''}>
          <ellipse cx="132" cy="40" rx="46" ry="18" fill="url(#htube-ember)" filter="url(#htube-blur)" />
          <line x1="88" y1="40" x2="176" y2="40" stroke="#fff3c4" strokeWidth="2.8" strokeLinecap="round" />
          <rect x="106" y="37" width="52" height="6" rx="3" fill="#ff9e2c" opacity="0.88" />
        </g>

        {/* Glass Specular Sheen */}
        <path
          d="M 60 15 L 194 15 Q 222 15 228 32 L 234 36 Q 238 40 234 44 L 228 48 Q 222 65 194 65 L 60 65 Q 52 65 52 40 Q 52 15 60 15 Z"
          fill="url(#htube-glass)"
        />
        <line x1="66" y1="22" x2="188" y2="22" stroke="rgba(255,250,240,0.3)" strokeWidth="2" strokeLinecap="round" />

        {/* Protective Brass Retaining Grille Bars */}
        <g stroke="#b8945e" strokeWidth="1.6" opacity="0.48">
          <line x1="0" y1="26" x2="260" y2="26" />
          <line x1="0" y1="54" x2="260" y2="54" />
        </g>
      </svg>
    </div>
  );
};
