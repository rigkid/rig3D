#pragma once

#include "core/pack/IPack.h"
namespace rigkit {

/**
 * @brief Code pack - files the 3D scene `.rig` codecs on `MEcs::serializers()`.
 * @details Covers `CMesh`, `CSpline3d`, `CNurbsSurface`, `CCamera`, `CLight`,
 * `CRenderMaterial`, and `CRenderEnvironment`. It owns codecs only: the
 * components are registered by **rigComponent**, and GL present stays in
 * **rigRender3D**. Add it to an app that saves or loads 3D scenes.
 */
class rig3D : public IPack {
  public:
	rig3D();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
