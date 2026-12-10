// This is the source code of senatorGram for Desktop.
//
// Based on AyuGram for Desktop (GPL v3, @Radolyn) and Telegram Desktop.
#pragma once

#include "settings/settings_common.h"
#include "settings/settings_common_session.h"

namespace Window {
class SessionController;
} // namespace Window

namespace Settings {

class SenatorMain : public Section<SenatorMain> {
public:
	SenatorMain(QWidget *parent, not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();
};

class SenatorAppearance : public Section<SenatorAppearance> {
public:
	SenatorAppearance(QWidget *parent, not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();
};

[[nodiscard]] Type SenatorMainId();
[[nodiscard]] Type SenatorAppearanceId();

} // namespace Settings
