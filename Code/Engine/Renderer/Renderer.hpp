#pragma once

#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Game/EngineBuildPreferences.hpp"

#include <map>
#include <string>
#include <vector>

//------------------------------------------------------------------------------------------------
struct ID3D11RasterizerState;
struct ID3D11RenderTargetView;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;

#define WIN32_LEAN_AND_MEAN

#define DX_SAFE_RELEASE(dxObject)\
{\
	if ((dxObject) != nullptr)\
	{\
		(dxObject)->Release();\
		(dxObject) = nullptr;\
	}\
}\

//------------------------------------------------------------------------------------------------
// #undefine OPAQUE after including the Windows or DirectX headers as they also define it
#if defined(OPAQUE)
#undef OPAQUE
#endif

//------------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
class Camera;
struct IntVec2;
class Texture;
class BitmapFont;

//------------------------------------------------------------------------------------------------
enum class RenderingType
{
	OPENGL,
	DIRECTX11,
	NUM_RENDERING_TYPES
};

//------------------------------------------------------------------------------------------------
enum class BlendMode
{
	ALPHA,
	ADDITIVE,
	OPAQUE,
	BLEND_STATES
};

//------------------------------------------------------------------------------------------------
enum class SamplerMode
{
	POINT_CLAMP,
	BILINEAR_CLAMP,
	POINT_WRAP,
	BILINEAR_WRAP,
	COUNT
};

//------------------------------------------------------------------------------------------------
enum class RasterizerMode
{
	SOLID_CULL_BACK,
	SOLID_CULL_NONE,
	SOLID_CULL_FRONT,
	WIREFRAME_CULL_NONE,
	WIREFRAME_CULL_BACK,
	COUNT
};

//------------------------------------------------------------------------------------------------
enum class DepthMode
{
	DISABLED,
	READ_ONLY_ALWAYS,
	READ_ONLY_LESS_EQUAL,
	READ_WRITE_LESS_EQUAL,
	COUNT
};

//------------------------------------------------------------------------------------------------
enum VertexType
{
	Vertex_PCU,
	Vertex_PCUTBN
};

//------------------------------------------------------------------------------------------------
struct RendererConfig
{
	bool m_isEnabled = true;
	RenderingType m_renderType = RenderingType::DIRECTX11;
};

//------------------------------------------------------------------------------------------------
// OpenGL-specific members
struct HDC__;
struct HGLRC__;
using HDC = HDC__*;
using HGLRC = HGLRC__*;

//------------------------------------------------------------------------------------------------
struct Lights
{
	Vec4 c_color;

	Vec3 c_lightWorldPosition;
	float c_firstPadding = 0.f;

	Vec3 c_spotForward;
	float c_ambience = 0.f;

	float innerRadius = 0.f;
	float outerRadius = 0.f;
	float innerDotProductThreshold = 0.f;
	float outerDotProductThreshold = 0.f;
};

//------------------------------------------------------------------------------------------------
struct LightConstants
{
	// Vec3  SunDirection;
	// float SunIntensity;

	Vec4 SunColor;
	Vec3 SunNormal;
	int NumLights = 0;
	Lights lightProperties[8];
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct PerFrameConstants
{
	float   c_time;
	int     c_debugInt;
	float   c_debugFloat;
	float   PADDING;
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct CameraConstants
{
	Mat44 WorldToCameraTransform;		   // View transform
	Mat44 CameraToRenderTransform;		   // Non-standard transform from game to DirectX conventions
	Mat44 RenderToClipTransform;		   // Projection transform
	Vec3 CameraPositionToWorld;
	float CameraConstantPadding;
};

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ModelConstants
{
	Mat44 ModelToWorldTransform;
	float ModelColor[4];
};

//------------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer(RendererConfig const& config);
	~Renderer();
	
	// Startup + Shutdown functionality
	void			Startup();
	void			Startup_DirectX11();
	void			Startup_OpenGL();
	void			Shutdown();
	void			Shutdown_DirectX11();
	void			Shutdown_OpenGL();

	// Startup - OpenGL Helpers
	void			CreateRenderingContext();
	void			DestroyRenderingContext();
	void			CreateDefaultOpenGLState();

	// Startup - DirectX11 Helpers
	void			CreateDeviceAndSwapChain();
	void			CreateDepthStencilResources();
	void			CreateRasterizerStates();
	void			CreateBlendStates();
	void			CreateSamplerStates();
	void			CreateDepthStencilStates();
	void			CreateDefaultBuffers();
	void			CreateDefaultAssets();
	void			ApplyStartupBindings();

	// Frame Rendering
	void			BeginFrame();
	void			EndFrame();

	// Rendering functions
	void			ClearScreen(Rgba8 const& clearColor);
	void			BeginCamera(Camera const& camera);
	void			EndCamera(Camera const& camera);

	// Drawing functions
	void			DrawVertexArray(int numVertexes, Vertex const* vertexes);
	void			DrawVertexArray(int numVertexes, VertexPCUTBN const* vertexes);
	void			BindTexture(Texture* textureOrNull, int textureSlotNumber = 0);
	void			BindTextureByName(std::string textureName, int textureSlotNumber = 0);

	// Shader functions
	Shader*			CreateShader(char const* shaderName, char const* shaderSource, VertexType vertexType = VertexType::Vertex_PCU);
	bool			CompileShaderToByteCode(std::vector<unsigned char>& outByteCode, char const* name, char const* source, char const* entryPoint, char const* target);
	void			BindShader(Shader* shader);

	// Texture and BitMapFont file import functions
	Texture*		CreateOrGetTextureFromFile(char const* fileDataPath, unsigned int mipLevels = 1);
	BitmapFont*		CreateOrGetBitmapFont(char const* imageFilePathWithoutExtension);

	// Vertex Buffer functions (DirectX 11)
	VertexBuffer*	CreateVertexBuffer(const unsigned int size, unsigned int stride, char const* debugName = nullptr);
	void			CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo);
	void			BindVertexBuffer(VertexBuffer* vbo);
	void			DrawVertexBuffer(VertexBuffer* vbo, unsigned int vertexCount);

	// Index Buffer functions (DirectX 11)
	IndexBuffer*	CreateIndexBuffer(unsigned int size, char const* debugName = nullptr);
	void			CopyCPUToGPU(void const* data, unsigned int size, IndexBuffer* ibo);
	void			BindIndexBuffer(IndexBuffer* ibo);
	void			DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount);

	// Constant Buffer functions (DirectX 11)
	ConstantBuffer* CreateConstantBuffer(const unsigned int size);
	void			CopyCPUToGPU(const void* data, unsigned int size, ConstantBuffer* cbo);
	void			BindConstantBuffer(int slot, ConstantBuffer* cbo);

	// Light Constants (DirectX 11)
	void			SetLightConstants(LightConstants const& lightConstants);

	// Per Frame Constants (DirectX 11)
	void			SetPerFrameConstants(float floatTime, int debugInt, float debugFloat, float padding);

	// State change function
	void			SetStatesIfChanged();
	void			ApplyOpenGLStatesIfChanged();
	void			SetDX11Modes(RasterizerMode rasterizerMode, BlendMode blendMode, SamplerMode samplerMode, DepthMode depthMode);
	void			SetBindings(Texture* texture, Shader* shader);
	void			SetBlendMode(BlendMode blendMode);
	void			SetSamplerMode(SamplerMode samplerMode, int samplerSlot = 0);
	void			SetRasterizerMode(RasterizerMode rasterizerMode);
	void			SetDepthMode(DepthMode depthMode);

	void			SetCameraConstants(Mat44 worldToCameraTransform, Mat44 cameraToRenderTransform, Mat44 renderToClipTransform, Vec3 cameraPositionToWorld, float cameraConstantPadding);

	void			ClearDepth();

	// Model Constants function
	void			SetModelConstants(const Mat44& modelToWorldTransform, const Rgba8& modelColor = Rgba8::WHITE);
	
	// Device DX11 Member Functions
	ID3D11Device*		GetDevice() const;
	ID3D11DeviceContext* GetDeviceContext() const;

public:
	RenderingType				m_renderType;

	VertexBuffer*				m_immediateVBO									= nullptr;
	VertexBuffer*				m_immediateVBO_PCUTBN							= nullptr;

	// Core DX11 Member Variables
	ID3D11RenderTargetView*		m_renderTargetView								= nullptr;
	ID3D11Device*				m_device										= nullptr;
	ID3D11DeviceContext*		m_deviceContext									= nullptr;
	IDXGISwapChain*				m_swapChain										= nullptr;
	
	// Rasterizer DX11 Member Variables
	ID3D11RasterizerState*		m_rasterizerState								= nullptr;
	RasterizerMode				m_desiredRasterizerMode							= RasterizerMode::SOLID_CULL_NONE;
	ID3D11RasterizerState*		m_rasterizerStates[(int)(RasterizerMode::COUNT)];

	// Blending DX11 Member Variables
	ID3D11BlendState*			m_blendState									= nullptr;
	BlendMode					m_desiredBlendMode								= BlendMode::ALPHA;
	ID3D11BlendState*			m_blendStates[(int)(BlendMode::BLEND_STATES)]	= {};

	// Sampling DX11 Member Variables
	ID3D11SamplerState*			m_samplerState									= nullptr;
	SamplerMode					m_desiredSamplerMode							= SamplerMode::POINT_CLAMP;
	ID3D11SamplerState*			m_samplerStates[(int)(SamplerMode::COUNT)]				= {};

	// Depth Stencil DX11 Member Variables
	ID3D11Texture2D*			m_depthStencilTexture							= nullptr;
	ID3D11DepthStencilView*		m_depthStencilDSV								= nullptr;
	ID3D11DepthStencilState*	m_depthStencilStates[(int)DepthMode::COUNT]		= {};
	DepthMode					m_desiredDepthMode								= DepthMode::READ_WRITE_LESS_EQUAL;

	// Light Constants DX11 Member Variables
	ConstantBuffer*				m_lightCBO										= nullptr;

	// Per Frame Constants DX11 Member Variables
	ConstantBuffer*				m_perFrameCBO									= nullptr;

	// OpenGL Context Variables
	HDC							m_openGLDisplayContext							= nullptr;
	HGLRC						m_openGLRenderingContext						= nullptr;

	LightConstants  m_lightConstants;
	PerFrameConstants m_perFrameConstants;
	CameraConstants m_cameraConstants;

protected:
	std::vector<Shader*> m_loadedShaders;

	Shader* m_currentShader = nullptr;
	Shader* m_defaultShader = nullptr;

	Texture* m_defaultNormalTexture = nullptr;
	std::string m_normalTextureName = "DefaultNormalTexture";
	
	Texture* m_defaultSGETexture = nullptr;		// Spec Gloss Emit
	std::string m_sgeTextureName = "DefaultSGETexture";

	Texture* m_defaultMissingTexture = nullptr;
	std::string m_missingTextureName = "MissingTexture";

	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;

	Texture* m_defaultTexture = nullptr;

#if defined(ENGINE_DEBUG_RENDER)
	void* m_dxgiDebug = nullptr;
	void* m_dxgiDebugModule = nullptr;
#endif

private:
	Texture*	CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData);
	Texture*	CreateTextureFromFile(char const* fileDataPath, unsigned int mipLevels = 1);
	Texture*	GetTextureFromFileName(char const* fileDataPath, unsigned int mipLevels = 1);
	Texture*	CreateTextureFromImage(const Image& image, unsigned int mipLevels = 1);
	
	BitmapFont* CreateBitmapFont(char const* fontFilePathWithoutExtension);

	std::vector<Texture*> m_loadedTextures;
	std::map<std::string, BitmapFont*> m_loadedFonts;

public:
	RendererConfig m_config;
};

#if defined(ENGINE_DEBUG_RENDER)
static void SetD3D11ObjectName(ID3D11DeviceChild* object, char const* name);
#endif (ENGINE_DEBUG_RENDER)