// config.h
// ========
// Additional QMK configuration for walletburner/neuron:draco.

// Timing for tap vs. hold.
#define TAPPING_TERM 150

// Enables rapid tap into hold on the same key.
#define TAPPING_FORCE_HOLD
// Prevent rollover from triggering mods.
#define IGNORE_MOD_TAP_INTERRUPT
// Apply mods even on short mod hold.
#define PERMISSIVE_HOLD
