// This is the source code of senatorGram for Desktop.
//
// Based on AyuGram for Desktop (GPL v3, @Radolyn) and Telegram Desktop.
#include "ayu/ayu_senator.h"

#include "core/application.h"
#include "core/core_settings.h"

namespace Ayu {
namespace {

constexpr auto kSnowKey = "senatorSnow";

} // namespace

bool SenatorSnowEnabled() {
	return Core::App().settings().readPref<bool>(kSnowKey, false);
}

void SetSenatorSnowEnabled(bool value) {
	Core::App().settings().writePref<bool>(kSnowKey, value);
}

} // namespace Ayu
