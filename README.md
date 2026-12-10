# rig3D

3D scene `.rig` codecs for **RigKit**. GL-free; depends on **rigComponent** only.

`setup()` files these codecs on `MEcs::serializers()`:

| Component | Schema id |
|---|---|
| `CMesh` | `rig.geometry.mesh` |
| `CSpline3d` | `rig.geometry.spline3d` |
| `CNurbsSurface` | `rig.geometry.nurbs_surface` |
| `CCamera` | `rig.spatial.camera` |
| `CLight` | `rig.render.light`, `x.rigkit.light_shading` |
| `CRenderMaterial` | `rig.render.material` |
| `CRenderEnvironment` | `rig.render.environment` |

It does not register the components (that is **rigComponent**) and does not draw (that is **rigRender3D**).
Apps that present or edit 3D must list it in `app.json` and `registerPack` it (CMake may nest-fetch via **rigRender3D** / **rigMeshEdit** / **rigManifold**; runtime registration is still required):

```json
{
  "name": "rig3D",
  "url": "https://github.com/rigkid/rig3D.git",
  "ref": "main"
}
```

```cpp
packs->registerPack<rigkit::rig3D>();
packs->registerPack<rigkit::rigRender3D>();
```

## Style

Follow the [RigKit Style Guide](https://github.com/rigkid/RigKit/blob/main/docs/style.md) (`./tools/format.sh`, `./tools/install-hooks.sh`).

[API/docs](https://rigkid.github.io/rig3D/)
