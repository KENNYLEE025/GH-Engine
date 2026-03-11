#include "Engine/Renderer/DebugRenderer.hpp"

#include "Engine/Core/Timer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Renderer/BitmapFont.hpp"

#include <string>

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct DebugRender
{
	DebugRenderConfig m_config;
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
enum BillboardType
{
	WORLD_UP_CAMERA_FACING,
	FULL_CAMERA_FACING,
	WORLD_UP_CAMERA_OPPOSING,
	FULL_CAMERA_OPPOSING,
	BILLBOARD_TYPES
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
enum DebugObjectType
{
	SPHERE,
	CUBE,
	CYLINDER,
	CONE,
	ARROW,
	ARROW_BASIS,
	SCREEN_TEXT,
	WORLD_TEXT,
	WORLD_BILLBOARD_TEXT,
	MESSAGE,
	DEBUG_OBJECT_TYPES
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
enum DebugRenderSpace
{
	DEBUG_RENDER_WORLD,
	DEBUG_RENDER_SCREEN,
	DEBUG_RENDER_SPACES
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	std::string			m_text = "";
	float				m_textHeight = 0.f;
	Vec2				m_textAlignment;
	BillboardType		m_billboardType = WORLD_UP_CAMERA_FACING;
	DebugObjectType		m_objectType = SPHERE;
	DebugRenderSpace	m_renderSpace = DEBUG_RENDER_WORLD;
};

// Helper functions
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Rgba8 GetCurrentGeometryColor(DebugGeometry const* object)
{
	if (!object)	return Rgba8::WHITE;

	float fraction = (float)object->m_timer.GetElapsedFraction();
	fraction = GetClampedZeroToOne(fraction);

	unsigned char r = (unsigned char)Interpolate((float)object->m_startColor.r, (float)object->m_endColor.r, fraction);
	unsigned char g = (unsigned char)Interpolate((float)object->m_startColor.g, (float)object->m_endColor.g, fraction);
	unsigned char b = (unsigned char)Interpolate((float)object->m_startColor.b, (float)object->m_endColor.b, fraction);
	unsigned char a = (unsigned char)Interpolate((float)object->m_startColor.a, (float)object->m_endColor.a, fraction);

	return Rgba8(r, g, b, a);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void SetVertexTint(std::vector<Vertex>& verts, Rgba8 const& color)
{
	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex++)
	{
		verts[vertIndex].m_color = color;
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Rgba8 GetCurrentGeometryColorXRay(DebugGeometry const* object)
{
	Rgba8 color = GetCurrentGeometryColor(object);

	int lightenedColorFactor = 40;
	int lightenedAlphaFactor = 2;

	int r = color.r + lightenedColorFactor;
	int g = color.g + lightenedColorFactor;
	int b = color.b + lightenedColorFactor;
	int a = color.a / lightenedAlphaFactor;

	r = GetClamped(r, 0, 255);
	g = GetClamped(g, 0, 255);
	b = GetClamped(b, 0, 255);
	a = GetClamped(a, 0, 255);

	return Rgba8((unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Mat44 GetBillboardTransform(BillboardType billboardType, Camera const& camera, Vec3 const& position)
{
	Mat44 cameraTransform = camera.GetCameraToWorldTransform();

	Vec3 cameraForward = cameraTransform.GetIBasis3D();
	Vec3 cameraLeft = cameraTransform.GetJBasis3D();
	Vec3 cameraUp = cameraTransform.GetKBasis3D();
	Vec3 cameraPosition = cameraTransform.GetTranslation3D();

	Vec3 worldUp = Vec3(0.f, 0.f, 1.f);

	Vec3 iBasis;
	Vec3 jBasis;
	Vec3 kBasis;

	switch (billboardType)
	{
	case FULL_CAMERA_FACING:
	{
		iBasis = -cameraLeft;
		jBasis = cameraPosition - position;
		jBasis = jBasis.GetNormalized();
		kBasis = cameraUp;
		break;
	}


	case WORLD_UP_CAMERA_FACING:
	{
		jBasis = cameraPosition - position;
		jBasis.z = 0.f;
		jBasis = jBasis.GetNormalized();

		iBasis = CrossProduct3D(worldUp, jBasis).GetNormalized();
		kBasis = worldUp;
		break;
	}


	case FULL_CAMERA_OPPOSING:
	{
		iBasis = -cameraLeft;
		jBasis = cameraForward;
		jBasis = jBasis.GetNormalized();
		kBasis = cameraUp;
		break;
	}


	case WORLD_UP_CAMERA_OPPOSING:
	{
		jBasis = cameraForward;
		jBasis.z = 0.f;
		jBasis = jBasis.GetNormalized();

		iBasis = CrossProduct3D(worldUp, jBasis).GetNormalized();
		kBasis = worldUp;
		break;
	}

	default:
	{
		iBasis = -cameraLeft;
		jBasis = cameraPosition - position;
		jBasis = jBasis.GetNormalized();
		kBasis = cameraUp;
	}
	}

	Mat44 result;
	result.SetIJK3D(iBasis, jBasis, kBasis);
	result.SetTranslation3D(position);
	return result;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
	DebugRenderConfig m_config;
	BitmapFont* m_bitmapFont = nullptr;
	std::vector<DebugGeometry*> m_debugObjects;

	bool m_isDebugRenderVisible = false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderSystemStartup(const DebugRenderConfig& config)
{
	m_config.m_fontName = config.m_fontName;
	m_config.m_fontPath = config.m_fontPath;
	m_config.m_renderer = config.m_renderer;

	std::string bitmapFontFilePath = m_config.m_fontPath + m_config.m_fontName;
	m_bitmapFont = g_engine->m_renderer->CreateOrGetBitmapFont(bitmapFontFilePath.c_str());

	EventArgs args;
	g_engine->m_events->SubscribeEventCallbackFunction("DebugRenderClear", Command_DebugRenderClear);
	g_engine->m_events->SubscribeEventCallbackFunction("DebugRenderToggle", Command_DebugRenderToggle);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderSystemShutdown()
{
	DebugRenderClear();

	delete m_bitmapFont;
	m_bitmapFont = nullptr;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderSetVisible()
{
	m_isDebugRenderVisible = true;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderSetHidden()
{
	m_isDebugRenderVisible = false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderClear()
{
	for (DebugGeometry* debugObject : m_debugObjects)
	{
		delete debugObject;
		debugObject = nullptr;
	}
	m_debugObjects.clear();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderBeginFrame()
{
	for (int objectIndex = (int)m_debugObjects.size() - 1; objectIndex >= 0; objectIndex--)
	{
		DebugGeometry* object = m_debugObjects[objectIndex];
		if(object == nullptr)	continue;
		
		if (object->m_timer.HasPeriodElapsed())
		{
			delete object;
			m_debugObjects.erase(m_debugObjects.begin() + objectIndex);
		}
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderWorld(const Camera& camera)
{
	if (!m_isDebugRenderVisible)	return;
	
	m_config.m_renderer->BeginCamera(camera);
	
	m_config.m_renderer->SetBlendMode(BlendMode::OPAQUE);
	m_config.m_renderer->SetDepthMode(DepthMode::DISABLED);

	for (int objectIndex = 0; objectIndex < (int)m_debugObjects.size(); objectIndex++)
	{
		DebugGeometry* object = m_debugObjects[objectIndex];
		if (!object)						continue;
		if (object->m_renderSpace != DebugRenderSpace::DEBUG_RENDER_WORLD) continue;
		if (object->m_renderMode != DebugRenderMode::ALWAYS)				continue;


		if (object->m_isWireFrame)
		{
			m_config.m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
		}
		else
		{
			m_config.m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
		}

	
		std::vector<Vertex> drawVerts;

		if (object->m_objectType == WORLD_BILLBOARD_TEXT)
		{
			m_bitmapFont->AddVertsForText3DAtOriginXForward(drawVerts, object->m_textHeight, object->m_text, Rgba8::WHITE, 1.f, object->m_textAlignment);

			Mat44 billboardTransform = GetBillboardTransform(object->m_billboardType, camera, object->m_position);
			TransformVertexArray3D(drawVerts, billboardTransform);
		}
		else
		{
			drawVerts = object->m_vertexes;
		}
		if (object->m_objectType != ARROW_BASIS)
		{
			Rgba8 currentColor = GetCurrentGeometryColor(object);
			SetVertexTint(drawVerts, currentColor);
			m_config.m_renderer->SetSamplerMode(SamplerMode::POINT_CLAMP);
		}
		m_config.m_renderer->DrawVertexArray((int)drawVerts.size(), drawVerts.data());
	}

	m_config.m_renderer->SetBlendMode(BlendMode::ALPHA);
	m_config.m_renderer->SetDepthMode(DepthMode::READ_ONLY_LESS_EQUAL);


	// XRAY - First pass
	for (int objectIndex = 0; objectIndex < (int)m_debugObjects.size(); objectIndex++)
	{
		DebugGeometry* object = m_debugObjects[objectIndex];
		if (!object)						continue;
		if (object->m_renderSpace != DebugRenderSpace::DEBUG_RENDER_WORLD) continue;
		if (object->m_renderMode != DebugRenderMode::X_RAY)			continue;


		if (object->m_isWireFrame)
		{
			m_config.m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
		}
		else
		{
			m_config.m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
		}

		std::vector<Vertex> drawVerts;

		if (object->m_objectType == WORLD_BILLBOARD_TEXT)
		{
			m_bitmapFont->AddVertsForText3DAtOriginXForward(drawVerts, object->m_textHeight, object->m_text, Rgba8::WHITE, 1.f, object->m_textAlignment);

			Mat44 billboardTransform = GetBillboardTransform(object->m_billboardType, camera, object->m_position);
			TransformVertexArray3D(drawVerts, billboardTransform);
		}
		else
		{
			drawVerts = object->m_vertexes;
		}

		if (object->m_objectType != ARROW_BASIS)
		{
			Rgba8 currentColor = GetCurrentGeometryColorXRay(object);
			SetVertexTint(drawVerts, currentColor);
		}
		m_config.m_renderer->DrawVertexArray((int)drawVerts.size(), drawVerts.data());
	}
	
	m_config.m_renderer->SetBlendMode(BlendMode::OPAQUE);
	m_config.m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);

	// XRAY - second pass
	for (int objectIndex = 0; objectIndex < (int)m_debugObjects.size(); objectIndex++)
	{
		DebugGeometry* object = m_debugObjects[objectIndex];
		if (!object)						continue;
		if (object->m_renderSpace != DebugRenderSpace::DEBUG_RENDER_WORLD) continue;
		if (object->m_renderMode != DebugRenderMode::X_RAY 
			&& object->m_renderMode != DebugRenderMode::USE_DEPTH)			continue;

		if (object->m_isWireFrame)
		{
			m_config.m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
		}
		else
		{
			m_config.m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
		}

		std::vector<Vertex> drawVerts;

		if (object->m_objectType == WORLD_BILLBOARD_TEXT)
		{
			m_bitmapFont->AddVertsForText3DAtOriginXForward(drawVerts, object->m_textHeight, object->m_text, Rgba8::WHITE, 1.f, object->m_textAlignment);

			Mat44 billboardTransform = GetBillboardTransform(object->m_billboardType, camera, object->m_position);
			TransformVertexArray3D(drawVerts, billboardTransform);
		}
		else
		{
			drawVerts = object->m_vertexes;
		}

		if (object->m_objectType != ARROW_BASIS)
		{
			Rgba8 currentColor = GetCurrentGeometryColor(object);
			SetVertexTint(drawVerts, currentColor);
		}

		if (object->m_objectType == WORLD_TEXT || object->m_objectType == WORLD_BILLBOARD_TEXT)
		{
			m_config.m_renderer->BindTexture(&m_bitmapFont->GetTexture());
		}
		else
		{
			m_config.m_renderer->BindTexture(nullptr);
		}

		m_config.m_renderer->DrawVertexArray((int)drawVerts.size(), drawVerts.data());
	}

	m_config.m_renderer->EndCamera(camera);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderScreen(const Camera& camera)
{
	if (!m_isDebugRenderVisible)	return;

	m_config.m_renderer->BeginCamera(camera);

	m_config.m_renderer->SetDepthMode(DepthMode::DISABLED);
	m_config.m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);

	for (int objectIndex = 0; objectIndex < (int)m_debugObjects.size(); objectIndex++)
	{
		DebugGeometry* object = m_debugObjects[objectIndex];
		if (!object)							continue;
		if (object->m_renderSpace != DEBUG_RENDER_SCREEN)	continue;

		std::vector<Vertex> drawVerts = object->m_vertexes;
		Rgba8 currentColor = GetCurrentGeometryColor(object);

		if (object->m_objectType == SCREEN_TEXT)
		{
			AABB2 textBox(object->m_position.x, object->m_position.y, object->m_position.x + 300.f, object->m_position.y + object->m_textHeight);
			m_bitmapFont->AddVertsForTextInBox2D(drawVerts, object->m_text, textBox, object->m_textHeight, currentColor, 1.f, object->m_textAlignment);
		}
		else if (object->m_objectType == MESSAGE)
		{
			AABB2 messageBox(20.f, 20.f, 600.f, 50.f);
			m_bitmapFont->AddVertsForTextInBox2D(drawVerts, object->m_text, messageBox, 20.f, currentColor, 1.f, Vec2(0.f, 0.f));
		}

		if (object->m_objectType == SCREEN_TEXT || object->m_objectType == MESSAGE)
		{
			m_config.m_renderer->BindTexture(&m_bitmapFont->GetTexture());
		}
		else
		{
			m_config.m_renderer->BindTexture(nullptr);
		}

		m_config.m_renderer->DrawVertexArray((int)drawVerts.size(), drawVerts.data());
	}

	m_config.m_renderer->EndCamera(camera);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugRenderEndFrame()
{
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	debugObject->m_renderSpace = DEBUG_RENDER_WORLD;

	debugObject->m_isWireFrame = false;

	m_debugObjects.push_back(debugObject);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	debugObject->m_renderSpace = DEBUG_RENDER_WORLD;

	debugObject->m_isWireFrame = true;

	m_debugObjects.push_back(debugObject);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	debugObject->m_renderSpace = DEBUG_RENDER_WORLD;

	debugObject->m_isWireFrame = false;
	
	m_debugObjects.push_back(debugObject);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	debugObject->m_renderSpace = DEBUG_RENDER_WORLD;

	debugObject->m_isWireFrame = true;

	m_debugObjects.push_back(debugObject);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	debugObject->m_renderSpace = DEBUG_RENDER_WORLD;

	debugObject->m_isWireFrame = false;

	m_debugObjects.push_back(debugObject);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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
	debugObject->m_renderSpace = DEBUG_RENDER_WORLD;

	debugObject->m_isWireFrame = true;

	m_debugObjects.push_back(debugObject);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugAddBasis(const Mat44& transform, float duration, float length, float radius, float colorScale, float alphaScale, DebugRenderMode mode)
{
	std::vector<Vertex> arrowBasisVerts;
	DebugGeometry* object = new DebugGeometry(duration);

	Vec3 const origin = transform.GetTranslation3D();
	Vec3 const iBasis = transform.GetIBasis3D();
	Vec3 const jBasis = transform.GetJBasis3D();
	Vec3 const kBasis = transform.GetKBasis3D();

	object->m_objectType = DebugObjectType::ARROW_BASIS;


	unsigned char alphaValue = (unsigned char)GetClamped((int)(255.f * alphaScale), 0, 255);
	unsigned char colorValue = (unsigned char)GetClamped((int)(255.f * colorScale), 0, 255);

	Rgba8 xColor = Rgba8(colorValue, 0, 0, alphaValue);
	Rgba8 yColor = Rgba8(0, colorValue, 0, alphaValue);
	Rgba8 zColor = Rgba8(0, 0, colorValue, alphaValue);

	AddVertsForArrow3D(arrowBasisVerts, origin, origin + iBasis.GetNormalized() * length, radius, xColor);
	AddVertsForArrow3D(arrowBasisVerts, origin, origin + jBasis.GetNormalized() * length, radius, yColor);
	AddVertsForArrow3D(arrowBasisVerts, origin, origin + kBasis.GetNormalized() * length, radius, zColor);

	object->m_position = origin;
	object->m_vertexes = arrowBasisVerts;
	object->m_radius = radius;
	object->m_renderMode = mode;
	object->m_isWireFrame = false;
	object->m_renderSpace = DEBUG_RENDER_WORLD;

	m_debugObjects.push_back(object);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugAddWorldBasis(const Mat44& transform, float duration, DebugRenderMode mode)
{
	float const worldBasisLength = 1.f;
	float const worldBasisRadius = 0.05f;
	float const worldBasisColorScale = 1.f;
	float const worldBasisAlphaScale = 1.f;
	DebugAddBasis(transform, duration, worldBasisLength, worldBasisRadius, worldBasisColorScale, worldBasisAlphaScale, mode);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugAddWorldText(const std::string& text, const Mat44& transform, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	std::vector<Vertex> verts;
	m_bitmapFont->AddVertsForText3DAtOriginXForward(verts, textHeight, text, startColor, 1.f, alignment);
	TransformVertexArray3D(verts, transform);

	DebugGeometry* object = new DebugGeometry(duration);
	object->m_vertexes = verts;
	object->m_position = transform.GetTranslation3D();
	object->m_text = text;
	object->m_textHeight = textHeight;
	object->m_textAlignment = alignment;
	object->m_startColor = startColor;
	object->m_endColor = endColor;
	object->m_renderMode = mode;
	object->m_renderSpace = DEBUG_RENDER_WORLD;
	object->m_objectType = WORLD_TEXT;

	m_debugObjects.push_back(object);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText(const std::string& text, const Vec3& origin, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor, const Rgba8& endColor, DebugRenderMode mode)
{
	DebugGeometry* object = new DebugGeometry(duration);
	object->m_text = text;
	object->m_position = origin;
	object->m_textHeight = textHeight;
	object->m_textAlignment = alignment;
	object->m_startColor = startColor;
	object->m_endColor = endColor;
	object->m_renderMode = mode;
	object->m_renderSpace = DEBUG_RENDER_WORLD;
	object->m_billboardType = FULL_CAMERA_FACING;
	object->m_objectType = WORLD_BILLBOARD_TEXT;

	m_debugObjects.push_back(object);	
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugAddScreenText(const std::string& text, const AABB2& box, float cellHeight, const Vec2& alignment, float duration, const Rgba8& startColor, const Rgba8& endColor)
{
	DebugGeometry* object = new DebugGeometry(duration);
	object->m_text = text;
	object->m_position = Vec3(box.m_mins.x, box.m_mins.y, 0.f);
	object->m_textHeight = cellHeight;
	object->m_textAlignment = alignment;
	object->m_startColor = startColor;
	object->m_endColor = endColor;
	object->m_renderSpace = DEBUG_RENDER_SCREEN;
	object->m_objectType = SCREEN_TEXT;
	m_debugObjects.push_back(object);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DebugAddMessage(const std::string& text, float duration, const Rgba8& startColor, const Rgba8& endColor)
{
	DebugGeometry* object = new DebugGeometry(duration);
	object->m_objectType = MESSAGE;
	object->m_text = text;
	object->m_startColor = startColor;
	object->m_endColor = endColor;
	object->m_renderSpace = DEBUG_RENDER_SCREEN;
	m_debugObjects.push_back(object);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool Command_DebugRenderClear([[maybe_unused]] EventArgs& args)
{
	DebugRenderClear();
	return true;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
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