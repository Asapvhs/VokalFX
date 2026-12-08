#pragma once

// Tum parametre kimlikleri tek yerde: islemci ve arayuz ayni isimleri kullanir.
namespace ParamID
{
    inline constexpr const char* inGain = "in_gain";
    inline constexpr const char* outGain = "out_gain";
    inline constexpr const char* mix = "mix";

    inline constexpr const char* eqOn = "eq_on";
    inline constexpr const char* eqLowCut = "eq_lowcut";
    inline constexpr const char* eqLow = "eq_low";
    inline constexpr const char* eqMid = "eq_mid";
    inline constexpr const char* eqAir = "eq_air";

    inline constexpr const char* distOn = "dist_on";
    inline constexpr const char* distDrive = "dist_drive";
    inline constexpr const char* distTone = "dist_tone";
    inline constexpr const char* distMix = "dist_mix";

    inline constexpr const char* choOn = "cho_on";
    inline constexpr const char* choRate = "cho_rate";
    inline constexpr const char* choDepth = "cho_depth";
    inline constexpr const char* choMix = "cho_mix";

    inline constexpr const char* flaOn = "fla_on";
    inline constexpr const char* flaRate = "fla_rate";
    inline constexpr const char* flaDepth = "fla_depth";
    inline constexpr const char* flaFeedback = "fla_fb";
    inline constexpr const char* flaMix = "fla_mix";

    inline constexpr const char* dlyOn = "dly_on";
    inline constexpr const char* dlyTime = "dly_time";
    inline constexpr const char* dlyFeedback = "dly_fb";
    inline constexpr const char* dlyMix = "dly_mix";

    inline constexpr const char* revOn = "rev_on";
    inline constexpr const char* revSize = "rev_size";
    inline constexpr const char* revDamp = "rev_damp";
    inline constexpr const char* revMix = "rev_mix";
}
