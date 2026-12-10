// This is the source code of senatorGram for Desktop.
//
// Based on AyuGram for Desktop (GPL v3, @Radolyn) and Telegram Desktop.
#include "ayu/ui/settings/settings_senator.h"

#include "ayu/ayu_senator.h"
#include "ayu/ui/settings/ayu_builder.h"
#include "core/application.h"
#include "core/version.h"
#include "settings/sections/settings_main.h"
#include "settings/settings_builder.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "ui/rp_widget.h"
#include "ui/vertical_list.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

namespace Settings {

using namespace Builder;
using namespace AyuBuilder;

namespace {

const auto kAppearanceMeta = BuildHelper({
	.id = SenatorAppearance::Id(),
	.parentId = SenatorMain::Id(),
	.title = QStringLiteral("Оформление"),
	.icon = &st::menuIconPalette,
}, [](SectionBuilder &builder) {
	auto ayu = AyuSectionBuilder(builder);

	builder.addSkip();
	ayu.addToggle({
		.id = QStringLiteral("sg/snow"),
		.title = rpl::single(QStringLiteral("Снег")),
		.getter = [] { return Ayu::SenatorSnowEnabled(); },
		.setter = [](bool enabled) { Ayu::SetSenatorSnowEnabled(enabled); },
		.keywords = { QStringLiteral("snow"), QStringLiteral("снег") },
	});
	builder.addSkip();
	builder.addDividerText(rpl::single(QStringLiteral(
		"Снежинки в главном меню. Обычно они идут только в новогодние дни, "
		"эта галочка включает их всегда.")));
});

const auto kMainMeta = BuildHelper({
	.id = SenatorMain::Id(),
	.parentId = MainId(),
	.title = QStringLiteral("senatorGram"),
	.icon = &st::menuIconPremium,
}, [](SectionBuilder &builder) {
	builder.addSkip();
	builder.addSectionButton({
		.title = rpl::single(QStringLiteral("Оформление")),
		.targetSection = SenatorAppearance::Id(),
		.icon = { &st::menuIconPalette },
		.keywords = { QStringLiteral("appearance"), QStringLiteral("snow") },
	});
	builder.addSkip();
	builder.addButton({
		.title = rpl::single(QStringLiteral("Перезапустить senatorGram")),
		.onClick = [] { Core::Restart(); },
	});
	builder.addSkip();
	builder.addDividerText(rpl::single(QStringLiteral(
		"senatorGram для Windows — сборка на базе AyuGram Desktop. "
		"Отдельный раздел добавлен поверх стандартных настроек.")));
});

} // namespace

rpl::producer<QString> SenatorMain::title() {
	return rpl::single(QStringLiteral("senatorGram"));
}

SenatorMain::SenatorMain(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void SenatorMain::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMainMeta.build);
	Ui::ResizeFitChild(this, content);
}

rpl::producer<QString> SenatorAppearance::title() {
	return rpl::single(QStringLiteral("Оформление"));
}

SenatorAppearance::SenatorAppearance(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void SenatorAppearance::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kAppearanceMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type SenatorMainId() {
	return SenatorMain::Id();
}

Type SenatorAppearanceId() {
	return SenatorAppearance::Id();
}

} // namespace Settings
