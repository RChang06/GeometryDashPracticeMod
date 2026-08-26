#pragma once

class PlayerObject;

enum class ModeOverride { Default, Cube, Ship, Ball, Ufo, Wave, Robot, Spider, Swing };
enum class SpeedOverride { Default, Half, Normal, Double, Triple, Quad };
enum class SizeOverride { Default, Normal, Mini };

constexpr int kModeCount = 9;
constexpr int kSpeedCount = 6;
constexpr int kSizeCount = 3;

const char* modeName(ModeOverride v);
const char* speedName(SpeedOverride v);
const char* sizeName(SizeOverride v);

// each of these no-ops on Default so untouched settings keep gd's values
void applyMode(PlayerObject* p, ModeOverride mode);
void applySpeed(PlayerObject* p, SpeedOverride speed);
void applySize(PlayerObject* p, SizeOverride size);

template <typename T>
T cycleOverride(T v, int delta, int count) {
    return static_cast<T>(((static_cast<int>(v) + delta) % count + count) % count);
}
