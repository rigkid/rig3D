#include "rig3D.h"

#include "core/RigKitEngine.h"
#include "core/pack/PackRegistry.h"
#include "ecs/AddSerializer.h"
#include "ecs/MEcs.h"
#include "SceneSerializers.h"

#include <memory>
#include <spdlog/spdlog.h>

namespace rigkit {

rig3D::rig3D() : IPack("rig3D") {}

bool rig3D::init() {
	spdlog::info("[rig3D] init");
	return true;
}

void rig3D::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}
	scene::registerSceneSerializers(ecs->serializers());
	spdlog::info("[rig3D] filed 3D scene .rig codecs");
}

} // namespace rigkit

namespace {
struct rig3DRegistrar {
	rig3DRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rig3D", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rig3D>());
		});
	}
};
static rig3DRegistrar rig3D_auto_reg;
} // namespace
