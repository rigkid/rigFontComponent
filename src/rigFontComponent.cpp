#include "rigFontComponent.h"

#include "core/RigKitEngine.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "CFontAnchor.h"
#include "CFontAvar.h"
#include "CFontAxis.h"
#include "CFontCell.h"
#include "CFontComponent.h"
#include "CFontFaceSource.h"
#include "CFontGlyph.h"
#include "CFontGroup.h"
#include "CFontKern.h"
#include "CFontLayer.h"
#include "CFontMaster.h"

#include <spdlog/spdlog.h>

namespace rigkit {

rigFontComponent::rigFontComponent() : IPack("rigFontComponent") {}

bool rigFontComponent::init() {
	spdlog::info("[rigFontComponent] init (data-only)");
	return true;
}

void rigFontComponent::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}

	ecs->registerComponent<ecs::CFontFaceSource>("FontFaceSource", true);
	ecs->registerComponent<ecs::CFontLayer>("FontLayer", true);
	ecs->registerComponent<ecs::CFontGlyph>("FontGlyph", true);
	ecs->registerComponent<ecs::CFontComponent>("FontComponent", true);
	ecs->registerComponent<ecs::CFontAnchor>("FontAnchor", true);
	ecs->registerComponent<ecs::CFontKern>("FontKern", true);
	ecs->registerComponent<ecs::CFontGroup>("FontGroup", true);
	ecs->registerComponent<ecs::CFontAxis>("FontAxis", true);
	ecs->registerComponent<ecs::CFontAvar>("FontAvar", true);
	ecs->registerComponent<ecs::CFontCell>("FontCell", true);
	ecs->registerComponent<ecs::CFontMaster>("FontMaster", true);

	// .rig codecs for these PODs are filed by rigFont (the code pack).
}

} // namespace rigkit

namespace {
struct rigFontComponentRegistrar {
	rigFontComponentRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigFontComponent", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigFontComponent>());
		});
	}
};
static rigFontComponentRegistrar rigFontComponent_auto_reg;
} // namespace
