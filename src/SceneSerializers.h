#pragma once

/**
 * @file
 * @brief `.rig` codecs for the 3D scene PODs in **rigComponent**.
 */

namespace rigkit {
namespace project {
class ComponentSerializerRegistry;
}

namespace scene {

/**
 * @brief File the 3D scene codecs on a document registry.
 * @details Call from `rig3D::setup` with `ecs->serializers()`. Covers
 * `CMesh` (`rig.geometry.mesh`), `CSpline3d`, `CNurbsSurface`, `CCamera`,
 * `CLight` (+ `x.rigkit.light_shading`), `CRenderMaterial`, and
 * `CRenderEnvironment`. It does not register the components themselves and
 * does not touch the GPU.
 */
void registerSceneSerializers(project::ComponentSerializerRegistry& registry);

} // namespace scene
} // namespace rigkit
