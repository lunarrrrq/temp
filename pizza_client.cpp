// Pizza Client - safe native C++ menu-state scaffold
// Target: Android ARM64 (Quest 3 / Android), NDK r26+
//
// IMPORTANT:
// This file provides the branded feature/menu state API only. It does NOT hook
// Unity/IL2CPP, draw an in-game overlay, modify game memory, or send network
// messages. An authorized game-specific UI/adapter is required for those parts.
// All feature values below are local settings placeholders until such an
// adapter is implemented.

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

#if defined(__ANDROID__)
#include <jni.h>
#include <android/log.h>
#define PIZZA_EXPORT extern "C" __attribute__((visibility("default")))
#else
#define PIZZA_EXPORT extern "C"
#endif

namespace pizza {

enum FeatureId : int32_t {
    kFullBright = 0,
    kNightVision,
    kFogOverride,
    kWideFov,
    kPracticeSpeed,
    kPracticeJump,
    kCount
};

struct FeatureDefinition {
    int32_t id;
    const char* category;
    const char* label;
    const char* description;
};

constexpr std::array<FeatureDefinition, kCount> kFeatures{{
    {kFullBright,    "PIZZA VISUALS",  "Pizza Brightness",  "Local visual-setting placeholder; requires a game adapter."},
    {kNightVision,   "PIZZA VISUALS",  "Pizza Night Vision", "Local visual-setting placeholder; requires a game adapter."},
    {kFogOverride,   "PIZZA VISUALS",  "Pizza Fog Control",  "Local visual-setting placeholder; requires a game adapter."},
    {kWideFov,       "PIZZA VISUALS",  "Pizza Wide View",    "Local camera-setting placeholder; requires a game adapter."},
    {kPracticeSpeed, "PIZZA PRACTICE", "Pizza Practice Speed", "Offline/practice-only setting placeholder; not applied to a live game."},
    {kPracticeJump,  "PIZZA PRACTICE", "Pizza Practice Jump",  "Offline/practice-only setting placeholder; not applied to a live game."}
}};

std::array<std::atomic<bool>, kCount> g_enabled{};

bool IsValidId(int32_t id) noexcept {
    return id >= 0 && id < kCount;
}

} // namespace pizza

// Stable branding strings for the UI layer.
PIZZA_EXPORT const char* PizzaClient_GetName() noexcept {
    return "PIZZA CLIENT";
}

PIZZA_EXPORT const char* PizzaClient_GetVersion() noexcept {
    return "Pizza Client 1.0";
}

PIZZA_EXPORT const char* PizzaClient_GetStatus() noexcept {
    return "Pizza Client loaded - waiting for an authorized game adapter";
}

PIZZA_EXPORT std::size_t PizzaClient_GetFeatureCount() noexcept {
    return pizza::kFeatures.size();
}

// The returned strings are static and remain valid for the lifetime of the library.
PIZZA_EXPORT bool PizzaClient_GetFeatureInfo(
    std::size_t index,
    int32_t* outId,
    const char** outCategory,
    const char** outLabel,
    const char** outDescription,
    bool* outEnabled) noexcept {

    if (index >= pizza::kFeatures.size() || !outId || !outCategory ||
        !outLabel || !outDescription || !outEnabled) {
        return false;
    }

    const auto& feature = pizza::kFeatures[index];
    *outId = feature.id;
    *outCategory = feature.category;
    *outLabel = feature.label;
    *outDescription = feature.description;
    *outEnabled = pizza::g_enabled[static_cast<std::size_t>(feature.id)].load(
        std::memory_order_relaxed);
    return true;
}

PIZZA_EXPORT bool PizzaClient_SetFeatureEnabled(int32_t id, bool enabled) noexcept {
    if (!pizza::IsValidId(id)) return false;
    pizza::g_enabled[static_cast<std::size_t>(id)].store(
        enabled, std::memory_order_relaxed);
    return true;
}

PIZZA_EXPORT bool PizzaClient_ToggleFeature(int32_t id) noexcept {
    if (!pizza::IsValidId(id)) return false;
    auto& value = pizza::g_enabled[static_cast<std::size_t>(id)];
    value.store(!value.load(std::memory_order_relaxed), std::memory_order_relaxed);
    return true;
}

PIZZA_EXPORT bool PizzaClient_IsFeatureEnabled(int32_t id) noexcept {
    if (!pizza::IsValidId(id)) return false;
    return pizza::g_enabled[static_cast<std::size_t>(id)].load(
        std::memory_order_relaxed);
}

PIZZA_EXPORT void PizzaClient_Reset() noexcept {
    for (auto& value : pizza::g_enabled) {
        value.store(false, std::memory_order_relaxed);
    }
}

#if defined(__ANDROID__)
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
    if (vm == nullptr) return JNI_ERR;
    __android_log_print(ANDROID_LOG_INFO, "PizzaClient", "Pizza Client native library loaded");
    return JNI_VERSION_1_6;
}
#endif
