#include "SceneSerializers.h"

#include "core/TypeJson.h"
#include "ecs/AddSerializer.h"
#include "ecs/EntityIdRemap.h"
#include "CCamera.h"
#include "CLight.h"
#include "CMesh.h"
#include "CNurbsSurface.h"
#include "CRenderEnvironment.h"
#include "CRenderMaterial.h"
#include "CSpline3d.h"
#include "MeshFaces.h"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace rigkit {
namespace scene {
namespace {

using project::entityIdFromString;
using project::EntityIdMap;
using project::entityIdString;
using project::ordered_json;

bool serializeSpline3d(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CSpline3d>(e)) {
		return false;
	}
	const auto& s = reg.get<ecs::CSpline3d>(e);
	j["degree"] = s.degree;
	if (s.closed) {
		j["closed"] = true;
	}
	j["controlPoints"] = ordered_json::array();
	for (const auto& p : s.controlPoints) {
		j["controlPoints"].push_back(vec3ToJson(p));
	}
	j["knots"] = s.knots;
	if (!s.weights.empty()) {
		j["weights"] = s.weights;
	}
	if (!s.fitPoints.empty()) {
		j["fitPoints"] = ordered_json::array();
		for (const auto& p : s.fitPoints) {
			j["fitPoints"].push_back(vec3ToJson(p));
		}
	}
	return true;
}

bool deserializeSpline3d(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CSpline3d s;
	s.degree = j.value("degree", s.degree);
	s.closed = j.value("closed", s.closed);
	if (j.contains("controlPoints") && j["controlPoints"].is_array()) {
		for (const auto& p : j["controlPoints"]) {
			s.controlPoints.push_back(vec3FromJson(p));
		}
	}
	if (j.contains("knots") && j["knots"].is_array()) {
		for (const auto& k : j["knots"]) {
			s.knots.push_back(k.get<float>());
		}
	}
	if (j.contains("weights") && j["weights"].is_array()) {
		for (const auto& w : j["weights"]) {
			s.weights.push_back(w.get<float>());
		}
	}
	if (j.contains("fitPoints") && j["fitPoints"].is_array()) {
		for (const auto& p : j["fitPoints"]) {
			s.fitPoints.push_back(vec3FromJson(p));
		}
	}
	reg.emplace_or_replace<ecs::CSpline3d>(e, std::move(s));
	return true;
}

bool serializeNurbsSurface(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CNurbsSurface>(e)) {
		return false;
	}
	const auto& s = reg.get<ecs::CNurbsSurface>(e);
	j["degreeU"] = s.degreeU;
	j["degreeV"] = s.degreeV;
	j["countU"] = s.countU;
	j["countV"] = s.countV;
	j["controlPoints"] = ordered_json::array();
	for (const auto& p : s.controlPoints) {
		j["controlPoints"].push_back(vec3ToJson(p));
	}
	j["knotsU"] = s.knotsU;
	j["knotsV"] = s.knotsV;
	if (!s.weights.empty()) {
		j["weights"] = s.weights;
	}
	if (s.closedU) {
		j["closedU"] = true;
	}
	if (s.closedV) {
		j["closedV"] = true;
	}
	return true;
}

bool deserializeNurbsSurface(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CNurbsSurface s;
	s.degreeU = j.value("degreeU", s.degreeU);
	s.degreeV = j.value("degreeV", s.degreeV);
	s.countU = j.value("countU", s.countU);
	s.countV = j.value("countV", s.countV);
	s.closedU = j.value("closedU", s.closedU);
	s.closedV = j.value("closedV", s.closedV);
	if (j.contains("controlPoints") && j["controlPoints"].is_array()) {
		for (const auto& p : j["controlPoints"]) {
			s.controlPoints.push_back(vec3FromJson(p));
		}
	}
	if (j.contains("knotsU") && j["knotsU"].is_array()) {
		for (const auto& k : j["knotsU"]) {
			s.knotsU.push_back(k.get<float>());
		}
	}
	if (j.contains("knotsV") && j["knotsV"].is_array()) {
		for (const auto& k : j["knotsV"]) {
			s.knotsV.push_back(k.get<float>());
		}
	}
	if (j.contains("weights") && j["weights"].is_array()) {
		for (const auto& w : j["weights"]) {
			s.weights.push_back(w.get<float>());
		}
	}
	reg.emplace_or_replace<ecs::CNurbsSurface>(e, std::move(s));
	return true;
}

const char* meshModeName(ecs::CMesh::Mode mode) {
	switch (mode) {
	case ecs::CMesh::Mode::Triangles:
		return "Triangles";
	case ecs::CMesh::Mode::Lines:
		return "Lines";
	case ecs::CMesh::Mode::LineStrip:
		return "LineStrip";
	}
	return "Triangles";
}

ecs::CMesh::Mode meshModeFromName(const std::string& name) {
	if (name == "Lines") {
		return ecs::CMesh::Mode::Lines;
	}
	if (name == "LineStrip") {
		return ecs::CMesh::Mode::LineStrip;
	}
	return ecs::CMesh::Mode::Triangles;
}

bool serializeMesh(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CMesh>(e)) {
		return false;
	}
	const auto& m = reg.get<ecs::CMesh>(e);
	j["mode"] = meshModeName(m.mode);
	ordered_json positions = ordered_json::array();
	for (const auto& p : m.positions) {
		positions.push_back(vec3ToJson(p));
	}
	j["positions"] = std::move(positions);
	j["indices"] = m.indices;
	if (!m.loops.empty()) {
		j["loops"] = m.loops;
		j["loopSizes"] = m.loopSizes;
	}
	if (!m.faceColors.empty()) {
		ordered_json colors = ordered_json::array();
		for (const auto& c : m.faceColors) {
			colors.push_back(vec4ToJson(c));
		}
		j["faceColors"] = std::move(colors);
	}
	if (!m.facePalette.empty()) {
		j["facePalette"] = m.facePalette;
	}
	if (!m.texcoords.empty()) {
		ordered_json uvs = ordered_json::array();
		for (const auto& t : m.texcoords) {
			uvs.push_back(vec2ToJson(t));
		}
		j["texcoords"] = std::move(uvs);
	}
	if (!m.normals.empty()) {
		ordered_json ns = ordered_json::array();
		for (const auto& n : m.normals) {
			ns.push_back(vec3ToJson(n));
		}
		j["normals"] = std::move(ns);
	}
	return true;
}

bool deserializeMesh(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CMesh m;
	m.mode = meshModeFromName(j.value("mode", std::string("Triangles")));
	// Contract wire is tightly packed float[] (x0,y0,z0,...). Kit-written
	// round-trips may still carry nested [x,y,z] rows - accept both.
	if (j.contains("positions") && j["positions"].is_array() && !j["positions"].empty()) {
		const auto& positions = j["positions"];
		if (positions[0].is_number()) {
			for (size_t i = 0; i + 2 < positions.size(); i += 3) {
				m.positions.emplace_back(positions[i].get<float>(), positions[i + 1].get<float>(),
										 positions[i + 2].get<float>());
			}
		} else {
			for (const auto& p : positions) {
				m.positions.push_back(vec3FromJson(p));
			}
		}
	}
	if (j.contains("indices") && j["indices"].is_array()) {
		m.indices = j["indices"].get<std::vector<uint32_t>>();
	}
	if (j.contains("loops") && j["loops"].is_array()) {
		m.loops = j["loops"].get<std::vector<uint32_t>>();
	}
	if (j.contains("loopSizes") && j["loopSizes"].is_array()) {
		m.loopSizes = j["loopSizes"].get<std::vector<uint32_t>>();
	}
	if (j.contains("faceColors") && j["faceColors"].is_array()) {
		for (const auto& c : j["faceColors"]) {
			if (c.is_array() && c.size() >= 3) {
				m.faceColors.push_back(rgbaFromJson(c));
			}
		}
	}
	if (j.contains("facePalette") && j["facePalette"].is_array()) {
		m.facePalette = j["facePalette"].get<std::vector<uint8_t>>();
	}
	if (j.contains("texcoords") && j["texcoords"].is_array() && !j["texcoords"].empty()) {
		const auto& uvs = j["texcoords"];
		if (uvs[0].is_number()) {
			for (size_t i = 0; i + 1 < uvs.size(); i += 2) {
				m.texcoords.emplace_back(uvs[i].get<float>(), uvs[i + 1].get<float>());
			}
		} else {
			for (const auto& t : uvs) {
				m.texcoords.push_back(vec2FromJson(t));
			}
		}
	}
	if (j.contains("normals") && j["normals"].is_array() && !j["normals"].empty()) {
		const auto& ns = j["normals"];
		if (ns[0].is_number()) {
			for (size_t i = 0; i + 2 < ns.size(); i += 3) {
				m.normals.emplace_back(ns[i].get<float>(), ns[i + 1].get<float>(),
									   ns[i + 2].get<float>());
			}
		} else {
			for (const auto& n : ns) {
				m.normals.push_back(vec3FromJson(n));
			}
		}
		if (m.normals.size() != m.positions.size()) {
			m.normals.clear();
		}
	}
	if (!m.loopSizes.empty()) {
		ecs::meshTriangulate(m);
	} else {
		ecs::meshFinishFaces(m);
	}
	reg.emplace_or_replace<ecs::CMesh>(e, m);
	return true;
}

bool serializeCamera(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CCamera>(e)) {
		return false;
	}
	const auto& c = reg.get<ecs::CCamera>(e);
	j["active"] = c.active;
	j["projection"] =
		(c.projection == ecs::CCamera::Projection::Orthographic) ? "orthographic" : "perspective";
	j["fovYDegrees"] = c.fovYDegrees;
	j["orthoHeight"] = c.orthoHeight;
	j["nearClip"] = c.nearClip;
	j["farClip"] = c.farClip;
	j["aspect"] = c.aspect;
	return true;
}

bool deserializeCamera(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CCamera c;
	c.active = j.value("active", c.active);
	c.projection = (j.value("projection", std::string("perspective")) == "orthographic")
					   ? ecs::CCamera::Projection::Orthographic
					   : ecs::CCamera::Projection::Perspective;
	c.fovYDegrees = j.value("fovYDegrees", c.fovYDegrees);
	c.orthoHeight = j.value("orthoHeight", c.orthoHeight);
	c.nearClip = j.value("nearClip", c.nearClip);
	c.farClip = j.value("farClip", c.farClip);
	c.aspect = j.value("aspect", c.aspect);
	reg.emplace_or_replace<ecs::CCamera>(e, c);
	return true;
}

const char* lightTypeString(ecs::CLight::Type type) {
	switch (type) {
	case ecs::CLight::Type::Point:
		return "point";
	case ecs::CLight::Type::Spot:
		return "spot";
	case ecs::CLight::Type::Directional:
	default:
		return "directional";
	}
}

ecs::CLight::Type lightTypeFromString(const std::string& type) {
	if (type == "point") {
		return ecs::CLight::Type::Point;
	}
	if (type == "spot") {
		return ecs::CLight::Type::Spot;
	}
	return ecs::CLight::Type::Directional;
}

bool serializeLight(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLight>(e)) {
		return false;
	}
	const auto& l = reg.get<ecs::CLight>(e);
	j["enabled"] = l.enabled;
	j["type"] = lightTypeString(l.type);
	j["rgb"] = rgbToJson({l.colorR, l.colorG, l.colorB});
	j["intensity"] = l.intensity;
	j["ambient"] = l.ambient;
	j["banded"] = l.banded;
	j["bands"] = l.bands;
	if (l.range > 0.f) {
		j["range"] = l.range;
	}
	if (l.type == ecs::CLight::Type::Spot) {
		if (l.innerConeDegrees != 0.f) {
			j["innerConeDegrees"] = l.innerConeDegrees;
		}
		j["outerConeDegrees"] = l.outerConeDegrees;
	}
	return true;
}

bool deserializeLight(entt::registry& reg, entt::entity e, const ordered_json& j) {
	auto& l = reg.get_or_emplace<ecs::CLight>(e);
	l.enabled = j.value("enabled", l.enabled);
	l.type = lightTypeFromString(j.value("type", std::string("directional")));
	if (j.contains("rgb")) {
		const glm::vec3 rgb = rgbFromJson(j["rgb"], {l.colorR, l.colorG, l.colorB});
		l.colorR = rgb.r;
		l.colorG = rgb.g;
		l.colorB = rgb.b;
	}
	l.intensity = j.value("intensity", l.intensity);
	l.ambient = j.value("ambient", l.ambient);
	l.banded = j.value("banded", l.banded);
	l.bands = j.value("bands", l.bands);
	l.range = j.value("range", l.range);
	l.innerConeDegrees = j.value("innerConeDegrees", l.innerConeDegrees);
	l.outerConeDegrees = j.value("outerConeDegrees", l.outerConeDegrees);
	return true;
}

/// Dither is a Kit shading choice with no Contract field, and the light schema
/// admits no extras, so it travels beside the light rather than inside it.
bool serializeLightShading(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLight>(e)) {
		return false;
	}
	const auto& l = reg.get<ecs::CLight>(e);
	if (!l.dither) {
		return false;
	}
	j["dither"] = l.dither;
	return true;
}

bool deserializeLightShading(entt::registry& reg, entt::entity e, const ordered_json& j) {
	auto& l = reg.get_or_emplace<ecs::CLight>(e);
	l.dither = j.value("dither", l.dither);
	return true;
}

/// HDRI asset document ids staged by deserialize until every entity exists.
/// Lives on the registry context so two documents never share it.
struct PendingEnvironmentHdri {
	std::unordered_map<entt::entity, std::string> byEntity;
};

PendingEnvironmentHdri& pendingEnvironmentHdri(entt::registry& reg) {
	return reg.ctx().emplace<PendingEnvironmentHdri>();
}

bool serializeEnvironment(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CRenderEnvironment>(e)) {
		return false;
	}
	const auto& env = reg.get<ecs::CRenderEnvironment>(e);
	if (env.hdri == entt::null) {
		j["hdri"] = nullptr;
	} else {
		j["hdri"] = entityIdString(env.hdri);
	}
	if (env.intensity != 1.f) {
		j["intensity"] = env.intensity;
	}
	return true;
}

bool deserializeEnvironment(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CRenderEnvironment env;
	if (j.contains("hdri") && j["hdri"].is_string()) {
		const auto id = j["hdri"].get<std::string>();
		env.hdri = entityIdFromString(id);
		if (env.hdri == entt::null && !id.empty()) {
			pendingEnvironmentHdri(reg).byEntity[e] = id;
		}
	}
	env.intensity = j.value("intensity", 1.f);
	reg.emplace_or_replace<ecs::CRenderEnvironment>(e, env);
	return true;
}

void remapEnvironment(entt::registry& reg, const EntityIdMap& idMap) {
	for (auto entity : reg.view<ecs::CRenderEnvironment>()) {
		auto& env = reg.get<ecs::CRenderEnvironment>(entity);
		if (env.hdri == entt::null) {
			continue;
		}
		const auto it = idMap.find(static_cast<std::uint32_t>(env.hdri));
		env.hdri = (it != idMap.end()) ? it->second : entt::null;
	}
}

void resolveEnvironment(entt::registry& reg,
						const std::unordered_map<std::string, entt::entity>& entityByDocumentId) {
	auto& pending = pendingEnvironmentHdri(reg).byEntity;
	for (auto it = pending.begin(); it != pending.end();) {
		if (!reg.valid(it->first) || !reg.all_of<ecs::CRenderEnvironment>(it->first)) {
			it = pending.erase(it);
			continue;
		}
		const auto found = entityByDocumentId.find(it->second);
		reg.get<ecs::CRenderEnvironment>(it->first).hdri =
			(found != entityByDocumentId.end()) ? found->second : entt::null;
		it = pending.erase(it);
	}
}

void clearPendingEnvironment(entt::registry& reg) {
	pendingEnvironmentHdri(reg).byEntity.clear();
}

/// Albedo map document ids staged by deserialize until every entity exists.
/// Lives on the registry context so two documents never share it.
struct PendingMaterialAlbedo {
	std::unordered_map<entt::entity, std::string> byEntity;
};

PendingMaterialAlbedo& pendingMaterialAlbedo(entt::registry& reg) {
	return reg.ctx().emplace<PendingMaterialAlbedo>();
}

bool serializeRenderMaterial(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CRenderMaterial>(e)) {
		return false;
	}
	const auto& m = reg.get<ecs::CRenderMaterial>(e);
	if (m.albedoR != 1.f || m.albedoG != 1.f || m.albedoB != 1.f) {
		j["albedoRgb"] = rgbToJson({m.albedoR, m.albedoG, m.albedoB});
	}
	if (m.albedoMap != entt::null) {
		j["albedoMap"] = entityIdString(m.albedoMap);
	}
	if (m.metallic != 0.f) {
		j["metallic"] = m.metallic;
	}
	if (m.roughness != 1.f) {
		j["roughness"] = m.roughness;
	}
	if (m.emissiveR != 0.f || m.emissiveG != 0.f || m.emissiveB != 0.f) {
		j["emissive"] = rgbToJson({m.emissiveR, m.emissiveG, m.emissiveB});
	}
	return true;
}

bool deserializeRenderMaterial(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CRenderMaterial m;
	if (j.contains("albedoRgb")) {
		const glm::vec3 albedo = rgbFromJson(j["albedoRgb"], {1.f, 1.f, 1.f});
		m.albedoR = albedo.r;
		m.albedoG = albedo.g;
		m.albedoB = albedo.b;
	}
	if (j.contains("albedoMap") && j["albedoMap"].is_string()) {
		const auto id = j["albedoMap"].get<std::string>();
		m.albedoMap = entityIdFromString(id);
		if (m.albedoMap == entt::null && !id.empty()) {
			pendingMaterialAlbedo(reg).byEntity[e] = id;
		}
	}
	m.metallic = j.value("metallic", m.metallic);
	m.roughness = j.value("roughness", m.roughness);
	if (j.contains("emissive")) {
		const glm::vec3 emissive = rgbFromJson(j["emissive"], {0.f, 0.f, 0.f});
		m.emissiveR = emissive.r;
		m.emissiveG = emissive.g;
		m.emissiveB = emissive.b;
	}
	reg.emplace_or_replace<ecs::CRenderMaterial>(e, m);
	return true;
}

void remapRenderMaterial(entt::registry& reg, const EntityIdMap& idMap) {
	for (auto entity : reg.view<ecs::CRenderMaterial>()) {
		auto& m = reg.get<ecs::CRenderMaterial>(entity);
		if (m.albedoMap == entt::null) {
			continue;
		}
		const auto it = idMap.find(static_cast<std::uint32_t>(m.albedoMap));
		m.albedoMap = (it != idMap.end()) ? it->second : entt::null;
	}
}

void resolveRenderMaterial(
	entt::registry& reg, const std::unordered_map<std::string, entt::entity>& entityByDocumentId) {
	auto& pending = pendingMaterialAlbedo(reg).byEntity;
	for (auto it = pending.begin(); it != pending.end();) {
		if (!reg.valid(it->first) || !reg.all_of<ecs::CRenderMaterial>(it->first)) {
			it = pending.erase(it);
			continue;
		}
		const auto found = entityByDocumentId.find(it->second);
		if (found != entityByDocumentId.end()) {
			reg.get<ecs::CRenderMaterial>(it->first).albedoMap = found->second;
		}
		it = pending.erase(it);
	}
}

void clearPendingRenderMaterial(entt::registry& reg) {
	pendingMaterialAlbedo(reg).byEntity.clear();
}

} // namespace

void registerSceneSerializers(project::ComponentSerializerRegistry& registry) {
	using project::addSerializer;

	addSerializer<ecs::CSpline3d>(registry, "Spline3d", "rig.geometry.spline3d", serializeSpline3d,
								  deserializeSpline3d);
	addSerializer<ecs::CNurbsSurface>(registry, "NurbsSurface", "rig.geometry.nurbs_surface",
									  serializeNurbsSurface, deserializeNurbsSurface);
	addSerializer<ecs::CMesh>(registry, "Mesh", "rig.geometry.mesh", serializeMesh,
							  deserializeMesh);
	addSerializer<ecs::CCamera>(registry, "Camera", "rig.spatial.camera", serializeCamera,
								deserializeCamera);
	addSerializer<ecs::CLight>(registry, "Light", "rig.render.light", serializeLight,
							   deserializeLight);
	addSerializer<ecs::CLight>(registry, "LightShading", "x.rigkit.light_shading",
							   serializeLightShading, deserializeLightShading);
	addSerializer<ecs::CRenderMaterial>(registry, "RenderMaterial", "rig.render.material",
										serializeRenderMaterial, deserializeRenderMaterial,
										remapRenderMaterial, {}, resolveRenderMaterial,
										clearPendingRenderMaterial);
	addSerializer<ecs::CRenderEnvironment>(
		registry, "RenderEnvironment", "rig.render.environment", serializeEnvironment,
		deserializeEnvironment, remapEnvironment, {}, resolveEnvironment, clearPendingEnvironment);
}

} // namespace scene
} // namespace rigkit
