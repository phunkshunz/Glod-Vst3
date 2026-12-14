import React from 'react';
import { DelayRange } from '../../fusion/types';

interface ToggleSwitchProps {
  value: DelayRange;
  onChange: (next: DelayRange) => void;
}

/**
 * Original horizontal brass slide selector switching between 1024-stage (max 20ms) and 4096-stage (max 200ms) BBD chips.
 */
export const ToggleSwitch: React.FC<ToggleSwitchProps> = ({ value, onChange }) => {
  const isLong = value === 'long';

  return (
    <div className="flex items-center gap-2 select-none">
      <button
        type="button"
        onClick={() => onChange('short')}
        className={`text-[10px] font-mono font-semibold cursor-pointer transition-colors ${
          !isLong ? 'text-[#9a4508]' : 'text-[#6c655a] hover:text-[#2a2723]'
        }`}
      >
        1024
      </button>

      <button
        type="button"
        onClick={() => onChange(isLong ? 'short' : 'long')}
        aria-label={`BBD-steg: ${isLong ? '4096 (200 ms)' : '1024 (20 ms)'}`}
        title="Växla mellan 1024-stegs BBD (max 20 ms) och 4096-stegs BBD (max 200 ms)"
        className="relative w-12 h-5 rounded-sm bg-[#1c1a17] border border-[#4b443b] shadow-inner cursor-pointer focus:outline-none focus-visible:ring-2 focus-visible:ring-[#b45309]/70"
      >
        <div
          className="absolute top-[2px] w-5 h-[14px] rounded-[2px] bg-gradient-to-b from-[#d8b474] via-[#b48947] to-[#7c5c2d] border border-[#181511] shadow-sm transition-transform duration-150"
          style={{ transform: `translateX(${isLong ? '24px' : '2px'})` }}
        />
      </button>

      <button
        type="button"
        onClick={() => onChange('long')}
        className={`text-[10px] font-mono font-semibold cursor-pointer transition-colors ${
          isLong ? 'text-[#9a4508]' : 'text-[#6c655a] hover:text-[#2a2723]'
        }`}
      >
        4096
      </button>
    </div>
  );
};
