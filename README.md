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

It does not register the components (that is rigComponent) and does not draw (that is rigRender3D).
Add it to an app `app.json` when the app saves or loads 3D scenes:

```json
{
  "name": "rig3D",
  "url": "https://github.com/rigkid/rig3D.git",
  "ref": "main"
}
```

## Style

Follow the [RigKit Style Guide](https://github.com/rigkid/RigKit/blob/main/docs/style.md) (`./tools/format.sh`, `./tools/install-hooks.sh`).

[API/docs](https://rigkid.github.io/rig3D/)
