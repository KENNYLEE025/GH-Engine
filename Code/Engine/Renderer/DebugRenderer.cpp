#include "Engine/Renderer/DebugRenderer.hpp"

#include "Engine/Core/Timer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Renderer/BitmapFont.hpp"

#include <string>

//-----------------------------------------------------------------------------------------------
struct DebugRender
{
	DebugRenderConfig m_config;

};

//-----------------------------------------------------------------------------------------------
enum BillboardType
{
	WORLD_UP_CAMERA_FACING,
	FULL_CAMERA_FACING,
	WORLD_UP_CAMERA_OPPOSING,
	FULL_CAMERA_OPPOSING,
	BILLBOARD_TYPES
};

enum DebugObjectType
{
	SPHERE,
	CUBE,
	CYLINDER,
	CONE,
	ARROW,
	ARROW_BASIS,
	DEBUG_OBJECT_TYPES
};

//-----------------------------------------------------------------------------------------------
struct DebugGeometry
{
	DebugGeometry(double durationSeconds) : m_timer(durationSeconds, &g_engine->m_systemClock)
	{ 
		m_timer.Start(); 
	}

	Rgba8 				m_startColor;
	Rgba8 				m_endColor;
	Timer 				m_timer;
	std::vector<Vertex> m_vertexes;
	Vec3 				m_position;
	float				m_radius = 0.f;
	bool				m_isWireFrame = false;
	EulerAngles			m_orientation;
	DebugRenderMode		m_renderMode;
	BillboardType		m_billboardType = WORLD_UP_CAMERA_FACING;
	DebugObjectType		m_objectType = SPHERE;
};


//-----------------------------------------------------------------------------------------------
namespace
{
	DebugRenderConfig m_config;
	DebugRenderMode m_debugRenderMode;

	BitmapFont* m_bitmapFont = nullptr;
	std::vector<DebugGeometry*> m_debugObjects;

	bool m_isDebugRenderVisible = false;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemStartup(const DebugRenderConfig& config)
{
	m_config.m_fontName = config.m_fontName;
	m_config.m_fontPath = config.m_fontPath;
	m_config.m_renderer = config.m_renderer;

	const char* bitmapFomtFilePath = (m_config.m_fontPath + m_config.m_fontName).c_str();
	m_bitmapFont = g_engine->m_renderer->CreateOrGetBitmapFont(bitmapFomtFilePath);

	EventArgs args;
	g_engine->m_events->SubscribeEventCallbackFunction("DebugRenderClear", Command_DebugRenderClear);
	g_engine->m_events->SubscribeEventCallbackFunction("DebugRenderToggle", Command_DebugRenderToggle);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemShutdown()
{
	DebugRenderClear();

	delete m_bitmapFont;
	m_bitmapFont = nullptr;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetVisible()
{
	m_isDebugRenderVisible = true;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetHidden()
{
	m_isDebugRenderVisible = false;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderClear()
{
	for (DebugGeometry* debugObject : m_debugObjects)
	{
		delete debugObject;
		debugObject = nullptr;
	}
	m_debugObjects.clear();
}

//-----------------------------------------------------------------------------------------------
void DebugRenderBeginFrame()
{
	for (int objectIndex = (int)m_debugObjects.size(); objectIndex >= 0; objectIndex--)
	{
		DebugGeometry* object = m_debugObjects[objectIndex];
		if (object->m_timer.HasPeriodElapsed())
		{
			delete object;
			m_debugObjects.erase(m_debugObjects.begin() + objectIndex);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderWorld(const Camera& camera)
{
	if (!m_isDebugRenderVisible)	return;
	
	g_engine->m_renderer->BeginCamera(camera);


	g_engine->m_renderer->EndCamera(camera);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderScreen(const Camera& camera)
{
	if (!m_isDebugRenderVisible)	return;

	g_engine->m_renderer->BeginCamera(camera);


	g_engine->m_renderer->EndCamera(camera);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderEndFrame()
{
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSphere(const Vec3& center, float radius, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts;
	AddVertsForSphere3D(verts, center, radius, startColor);
		
	DebugGeometry* debugObject = new DebugGeometry(duration);
	debugObject->m_vertexes = verts;
	debugObject->m_position = center;
	debugObject->m_radius = radius;
	debugObject->m_startColor = startColor;
	debugObject->m_endColor = endColor;
	debugObject->m_renderMode = mode;
	debugObject->m_objectType = SPHERE;

	debugObject->m_isWireFrame = false;

	m_debugObjects.push_back(debugObject);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireSphere(const Vec3& center, float radius, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts;
	AddVertsForSphere3D(verts, center, radius, startColor);

	DebugGeometry* debugObject = new DebugGeometry(duration);
	debugObject->m_vertexes = verts;
	debugObject->m_position = center;
	debugObject->m_radius = radius;
	debugObject->m_startColor = startColor;
	debugObject->m_endColor = endColor;
	debugObject->m_renderMode = mode;
	debugObject->m_objectType = SPHERE;

	debugObject->m_isWireFrame = true;

	m_debugObjects.push_back(debugObject);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldCylinder(const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts; 
	AddVertsForCylinder3D(verts, start, end, radius, startColor);

	DebugGeometry* debugObject = new DebugGeometry(duration);
	debugObject->m_vertexes = verts;
	debugObject->m_position = start;
	debugObject->m_radius = radius;
	debugObject->m_startColor = startColor;
	debugObject->m_endColor = endColor;
	debugObject->m_renderMode = mode;
	debugObject->m_objectType = CYLINDER;

	debugObject->m_isWireFrame = false;
	
	m_debugObjects.push_back(debugObject);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireCylinder(const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts;
	AddVertsForCylinder3D(verts, start, end, radius, startColor);

	DebugGeometry* debugObject = new DebugGeometry(duration);
	debugObject->m_vertexes = verts;
	debugObject->m_position = start;
	debugObject->m_radius = radius;
	debugObject->m_startColor = startColor;
	debugObject->m_endColor = endColor;
	debugObject->m_renderMode = mode;
	debugObject->m_objectType = CYLINDER;

	debugObject->m_isWireFrame = true;

	m_debugObjects.push_back(debugObject);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldArrow(const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts;
	AddVertsForArrow3D(verts, start, end, radius, startColor);

	DebugGeometry* debugObject = new DebugGeometry(duration);
	debugObject->m_vertexes = verts;
	debugObject->m_position = start;
	debugObject->m_radius = radius;
	debugObject->m_startColor = startColor;
	debugObject->m_endColor = endColor;
	debugObject->m_renderMode = mode;
	debugObject->m_objectType = ARROW;

	debugObject->m_isWireFrame = false;

	m_debugObjects.push_back(debugObject);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireArrow(const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts;
	AddVertsForArrow3D(verts, start, end, radius, startColor);

	DebugGeometry* debugObject = new DebugGeometry(duration);
	debugObject->m_vertexes = verts;
	debugObject->m_position = start;
	debugObject->m_radius = radius;
	debugObject->m_startColor = startColor;
	debugObject->m_endColor = endColor;
	debugObject->m_renderMode = mode;
	debugObject->m_objectType = ARROW;

	debugObject->m_isWireFrame = true;

	m_debugObjects.push_back(debugObject);
}

//-----------------------------------------------------------------------------------------------
void DebugAddBasis(const Mat44& transform, float duration, float length, float radius, float colorScale, float alphaScale, DebugRenderMode mode)
{
	// TODO: Clarify
	colorScale;
	alphaScale;

	std::vector<Vertex> arrowBasisVerts;
	DebugGeometry* object = new DebugGeometry(duration);

	Vec3 const origin = transform.GetTranslation3D();
	Vec3 const iBasis = transform.GetIBasis3D();
	Vec3 const jBasis = transform.GetJBasis3D();
	Vec3 const kBasis = transform.GetKBasis3D();

	object->m_objectType = DebugObjectType::ARROW_BASIS;

	AddVertsForArrow3D(arrowBasisVerts, origin, origin + iBasis.GetNormalized() * length, radius, Rgba8::RED);
	AddVertsForArrow3D(arrowBasisVerts, origin, origin + jBasis.GetNormalized() * length, radius, Rgba8::GREEN);
	AddVertsForArrow3D(arrowBasisVerts, origin, origin + kBasis.GetNormalized() * length, radius, Rgba8::BLUE);

	object->m_position = origin;
	object->m_vertexes = arrowBasisVerts;
	object->m_radius = radius;
	object->m_renderMode = mode;
	object->m_isWireFrame = false;

	m_debugObjects.push_back(object);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBasis(const Mat44& transform, float duration, DebugRenderMode mode)
{
	float const worldBasisLength = 1.f;
	float const worldBasisRadius = 0.05f;
	float const worldBasisColorScale = 1.f;
	float const worldBasisAlphaScale = 1.f;

	DebugAddBasis(transform, duration, worldBasisLength, worldBasisRadius, worldBasisColorScale, worldBasisAlphaScale, mode);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldText(const std::string& text, const Mat44& transform, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	text;
	transform;
	textHeight;
	alignment;
	duration;
	startColor;
	endColor;
	mode;
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText(const std::string& text, const Vec3& origin, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	text;
	origin;
	textHeight;
	alignment;
	duration;
	startColor;
	endColor;
	mode;
}

//-----------------------------------------------------------------------------------------------
void DebugAddScreenText(const std::string& text, const AABB2& box, float cellHeight, const Vec2& alignment, float duration, const Rgba8& startColor, const Rgba8& endColor)
{
	text;
	box;
	cellHeight;
	alignment;
	duration;
	startColor;
	endColor;
}


//-----------------------------------------------------------------------------------------------
void DebugAddMessage(const std::string& text, float duration, const Rgba8& startColor, const Rgba8& endColor)
{
	text;
	duration;
	duration;
	startColor;
	endColor;
}

//-----------------------------------------------------------------------------------------------
bool Command_DebugRenderClear([[maybe_unused]] EventArgs& args)
{
	DebugRenderClear();
	return true;
}

//-----------------------------------------------------------------------------------------------
bool Command_DebugRenderToggle([[maybe_unused]] EventArgs& args)
{
	if (m_isDebugRenderVisible)
	{
		DebugRenderSetHidden();
	}
	else
	{
		DebugRenderSetVisible();
	}
	return true;
}
