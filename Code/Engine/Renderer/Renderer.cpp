#pragma comment(lib, "opengl32.lib")
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/DefaultShader.hpp"

#include "ThirdParty/stb/stb_image.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vector>

// Open GL ----------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <GL/gl.h>

// DirectX 11 ----------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#if defined(ENGINE_DEBUG_RENDER)
#include <dxgidebug.h>
#pragma comment(lib, "dxguid.lib")
#endif

#if defined(ENGINE_DEBUG_RENDER)
#include <d3dcommon.h>
#endif

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
static const int k_cameraConstantSlot = 2;
static const int k_modelConstantSlot = 3;
static const int k_lightConstantSlot = 4;
static const int k_perFrameConstantSlot = 1;

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Renderer::Renderer(RendererConfig const& config)
	:m_config(config)
{
	m_renderType = config.m_renderType;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Renderer::~Renderer()
{

}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::Startup()
{
	if (m_renderType == RenderingType::OPENGL)
	{
		Startup_OpenGL();
	}
	else if (m_renderType == RenderingType::DIRECTX11)
	{
		for (int i = 0; i < (int)RasterizerMode::COUNT; i++)
		{
			m_rasterizerStates[i] = nullptr;
		}
		for (int i = 0; i < (int)BlendMode::BLEND_STATES; i++)
		{
			m_blendStates[i] = nullptr;
		}
		for (int i = 0; i < (int)SamplerMode::COUNT; i++)
		{
			m_samplerStates[i] = nullptr;
		}
		for (int i = 0; i < (int)DepthMode::COUNT; i++)
		{
			m_depthStencilStates[i] = nullptr;
		}

		Startup_DirectX11();
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{
	if (m_renderType == RenderingType::DIRECTX11)
	{
		Shutdown_DirectX11();
	}
	else if (m_renderType == RenderingType::OPENGL)
	{
		Shutdown_OpenGL();
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::Startup_DirectX11()
{
	CreateDeviceAndSwapChain();
	CreateDepthStencilResources();
	CreateDefaultBuffers();
	CreateRasterizerStates();
	CreateBlendStates();
	CreateDepthStencilStates();
	CreateSamplerStates();
	CreateDefaultAssets();
	ApplyStartupBindings();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::Startup_OpenGL()
{
	CreateRenderingContext();
	CreateDefaultOpenGLState();
	CreateDefaultAssets();

	m_desiredBlendMode = BlendMode::ALPHA;
	m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_NONE;

	SetStatesIfChanged();
	BindTexture(nullptr);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::Shutdown_DirectX11()
{
#if defined(ENGINE_DEBUG_RENDER)
	m_dxgiDebugModule = (void*)::LoadLibraryA("dxgidebug.dll");
	if (m_dxgiDebugModule == nullptr)
	{
		ERROR_AND_DIE("Could not load dxgidebug.dll");
	}

	typedef HRESULT(WINAPI* GetDebugModuleCB)(REFIID, void**);
	((GetDebugModuleCB)::GetProcAddress((HMODULE)m_dxgiDebugModule, "DXGIGetDebugInterface"))
		(__uuidof(IDXGIDebug), &m_dxgiDebug);
	if (m_dxgiDebug == nullptr)
	{
		ERROR_AND_DIE("Could not load debug module");
	}
#endif

	if (m_deviceContext)
	{
		m_deviceContext->ClearState();
		m_deviceContext->Flush();
	}

	delete m_immediateVBO;
	m_immediateVBO = nullptr;

	delete m_immediateVBO_PCUTBN;
	m_immediateVBO_PCUTBN = nullptr;

	delete m_cameraCBO;
	m_cameraCBO = nullptr;

	delete m_modelCBO;
	m_modelCBO = nullptr;

	delete m_lightCBO;
	m_lightCBO = nullptr;

	delete m_perFrameCBO;
	m_perFrameCBO = nullptr;

	for (Shader* shader : m_loadedShaders)
	{
		delete shader;
	}
	m_loadedShaders.clear();

	for (Texture* texture : m_loadedTextures)
	{
		delete texture;
	}
	m_loadedTextures.clear();

	for (auto& kv : m_loadedFonts)
	{
		delete kv.second;
	}
	m_loadedFonts.clear();;

	for (int i = 0; i < (int)BlendMode::BLEND_STATES; i++)
	{
		DX_SAFE_RELEASE(m_blendStates[i]);
	}

	for (int i = 0; i < (int)SamplerMode::COUNT; i++)
	{
		DX_SAFE_RELEASE(m_samplerStates[i]);
	}

	for (int i = 0; i < (int)RasterizerMode::COUNT; i++)
	{
		DX_SAFE_RELEASE(m_rasterizerStates[i]);
	}

	for (int i = 0; i < (int)DepthMode::COUNT; ++i)
	{
		DX_SAFE_RELEASE(m_depthStencilStates[i]);
	}

	DX_SAFE_RELEASE(m_depthStencilTexture);
	DX_SAFE_RELEASE(m_depthStencilDSV);

	// Release DirectX objects
	// DX_SAFE_RELEASE(m_rastersizerState);
	DX_SAFE_RELEASE(m_renderTargetView);
	DX_SAFE_RELEASE(m_swapChain);

	DX_SAFE_RELEASE(m_deviceContext);

	DX_SAFE_RELEASE(m_device);

#if defined(ENGINE_DEBUG_RENDER)
	((IDXGIDebug*)m_dxgiDebug)->ReportLiveObjects(
		DXGI_DEBUG_ALL,
		(DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL)
	);

	((IDXGIDebug*)m_dxgiDebug)->Release();
	m_dxgiDebug = nullptr;

	::FreeLibrary((HMODULE)m_dxgiDebugModule);
	m_dxgiDebugModule = nullptr;
#endif
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#if defined(ENGINE_DEBUG_RENDER)
static void SetD3D11ObjectName(ID3D11DeviceChild* object, char const* name)
{
	if (object == nullptr || name == nullptr)
	{
		return;
	}

	object->SetPrivateData(WKPDID_D3DDebugObjectName, (UINT)strlen(name), name);
}
#endif

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::Shutdown_OpenGL()
{
	for (Shader* shader : m_loadedShaders)
	{
		delete shader;
	}
	m_loadedShaders.clear();

	for (Texture* texture : m_loadedTextures)
	{
		delete texture;
	}
	m_loadedTextures.clear();

	for (auto& kv : m_loadedFonts)
	{
		delete kv.second;
	}
	m_loadedFonts.clear();

	DestroyRenderingContext();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateDeviceAndSwapChain()
{
	unsigned int deviceFlags = 0;
#if defined(ENGINE_DEBUG_RENDER)
	deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	// Create device and swap chain
	DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
	swapChainDesc.BufferDesc.Width = g_engine->m_window->GetClientDimensions().x;
	swapChainDesc.BufferDesc.Height = g_engine->m_window->GetClientDimensions().y;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 2;
	swapChainDesc.OutputWindow = (HWND)g_engine->m_window->GetHwnd();
	swapChainDesc.Windowed = true;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	HRESULT hr;
	hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, NULL, deviceFlags, nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc, &m_swapChain, &m_device, nullptr, &m_deviceContext);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create D3D 11 device and swap chain");
	}

	// Get back buffer texture
	ID3D11Texture2D* backBuffer;
	hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not get swap chain buffer");
	}

	hr = m_device->CreateRenderTargetView(backBuffer, NULL, &m_renderTargetView);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could create render target view for swap chain buffer");
	}

	backBuffer->Release();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateDepthStencilResources()
{
	D3D11_TEXTURE2D_DESC depthTextureDesc = {};
	depthTextureDesc.Width = g_engine->m_window->GetClientDimensions().x;
	depthTextureDesc.Height = g_engine->m_window->GetClientDimensions().y;
	depthTextureDesc.MipLevels = 1;
	depthTextureDesc.ArraySize = 1;
	depthTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	depthTextureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	depthTextureDesc.SampleDesc.Count = 1;

	HRESULT hr = m_device->CreateTexture2D(&depthTextureDesc, nullptr, &m_depthStencilTexture);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create texture for depth stencil");
	}

	hr = m_device->CreateDepthStencilView(m_depthStencilTexture, nullptr, &m_depthStencilDSV);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create depth stencil view");
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateRasterizerStates()
{
	D3D11_RASTERIZER_DESC rasterizerDesc = {};
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	HRESULT hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_BACK]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state for RasterizerMode::SOLID_CULL_BACK.");
	}

	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_NONE]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state for RasterizerMode::SOLID_CULL_NONE.");
	}


	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_FRONT;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_FRONT]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state for RasterizerMode::SOLID_CULL_FRONT.");
	}

	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::WIREFRAME_CULL_NONE]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state for RasterizerMode::WIREFRAME_CULL_NONE.");
	}

	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::WIREFRAME_CULL_BACK]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state for RasterizerMode::WIREFRAME_CULL_BACK.");
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateBlendStates()
{
	// OPAQUE STATE
	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.RenderTarget[0].BlendEnable = FALSE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	HRESULT hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int)(BlendMode::OPAQUE)]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateBlendState for BlendMode::Opaque failed")
	}

	// ALPHA STATE
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int)BlendMode::ALPHA]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateBlendState for BlendMode::ALPHA failed");

	}

	// ADDITIVE STATE
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int)BlendMode::ADDITIVE]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateBlendState for BlendMode::ADDITIVE failed");
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateSamplerStates()
{
	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	HRESULT hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)SamplerMode::POINT_CLAMP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateSamplerState for SamplerMode::POINT_CLAMP failed");
	}

	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)SamplerMode::BILINEAR_CLAMP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateSamplerState for SamplerMode::BILINEAR_CLAMP failed");
	}

	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)SamplerMode::POINT_WRAP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateSamplerState for SamplerMode::BILINEAR_CLAMP failed");
	}

	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)SamplerMode::BILINEAR_WRAP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateSamplerState for SamplerMode::BILINEAR_WRAP failed");
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateDepthStencilStates()
{
	// DEPTH STENCIL DESC -- DISABLED
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	depthStencilDesc.DepthEnable = FALSE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	depthStencilDesc.StencilEnable = FALSE;
	HRESULT hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::DISABLED]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState DISABLED failed");
	}

	// DEPTH STENCIL DESC -- READ_ONLY_ALWAYS
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	depthStencilDesc.StencilEnable = FALSE;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_ONLY_ALWAYS]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState READ_ONLY_ALWAYS failed");
	}

	// READ_ONLY_LESS_EQUAL
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	depthStencilDesc.StencilEnable = FALSE;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_ONLY_LESS_EQUAL]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState READ_ONLY_LESS_EQUAL failed");
	}

	// READ_WRITE_LESS_EQUAL
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	depthStencilDesc.StencilEnable = FALSE;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_WRITE_LESS_EQUAL]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState READ_ONLY_LESS_EQUAL failed");
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateDefaultBuffers()
{
	m_immediateVBO = CreateVertexBuffer(sizeof(Vertex), sizeof(Vertex));
	m_immediateVBO_PCUTBN = CreateVertexBuffer(sizeof(VertexPCUTBN), sizeof(VertexPCUTBN));

	m_cameraCBO = CreateConstantBuffer(sizeof(CameraConstants));
	m_modelCBO = CreateConstantBuffer(sizeof(ModelConstants));
	m_lightCBO = CreateConstantBuffer(sizeof(LightConstants));
	m_perFrameCBO = CreateConstantBuffer(sizeof(PerFrameConstants));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateDefaultAssets()
{
	// Default White Image
	Image defaultImage = Image(IntVec2(2, 2), Rgba8::WHITE);

	Image missingNormalTexture = Image(IntVec2(2, 2), Rgba8(127, 127, 255, 255));

	Image missingSGEImage = Image(IntVec2(2, 2), Rgba8(127, 127, 0, 255));

	Image missingTexture = Image(IntVec2(2, 2), Rgba8::BLACK);
	missingTexture.SetTexelColor(IntVec2(0, 0), Rgba8::MAGENTA);
	missingTexture.SetTexelColor(IntVec2(1, 1), Rgba8::MAGENTA);


	if (m_renderType == RenderingType::DIRECTX11)
	{
		m_defaultShader = CreateShader("Default", g_defaultShaderSource);
		GUARANTEE_OR_DIE(m_defaultShader, "Failed to create default shader");
		m_currentShader = m_defaultShader;

		m_defaultTexture = CreateTextureFromImage(defaultImage);

		m_defaultNormalTexture = CreateTextureFromImage(missingNormalTexture);
		m_defaultSGETexture = CreateTextureFromImage(missingSGEImage);
		m_defaultMissingTexture = CreateTextureFromImage(missingTexture);

	}
	else if (m_renderType == RenderingType::OPENGL)
	{
		m_defaultTexture = CreateTextureFromData("Default", defaultImage.GetDimensions(), 4, (uint8_t*)defaultImage.GetRawData());
	}


}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::ApplyStartupBindings()
{
	// Backwards Compatibility - SD1
	m_desiredBlendMode = BlendMode::ALPHA;
	m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_NONE;

	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, m_depthStencilDSV);

	SetStatesIfChanged();
	BindShader(m_defaultShader);
	BindTexture(nullptr);

	SetModelConstants(Mat44(), Rgba8::WHITE);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	if (m_renderType == RenderingType::OPENGL)
	{
		ApplyOpenGLStatesIfChanged();
		return;
	}
	if (m_renderType == RenderingType::DIRECTX11)
	{
		ID3D11DepthStencilState* desiredDepth = m_depthStencilStates[(int)m_desiredDepthMode];
		if (desiredDepth != nullptr)
		{
			m_deviceContext->OMSetDepthStencilState(desiredDepth, 0);
		}
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	if (m_renderType == RenderingType::OPENGL)
	{
		// Swap buffers A and B; A being the completed render while B draws the next render for the next frame
		SwapBuffers(m_openGLDisplayContext);
	}
	else if (m_renderType == RenderingType::DIRECTX11)
	{
		HRESULT hr = m_swapChain->Present(1, 0);
		if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET)
		{
			ERROR_AND_DIE("Device has been lost, application will now terminate");
		}
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateRenderingContext()
{
	// Creates an OpenGL rendering context (RC) and binds it to the current window's device context (DC)
	PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	memset(&pixelFormatDescriptor, 0, sizeof(pixelFormatDescriptor));
	pixelFormatDescriptor.nSize = sizeof(pixelFormatDescriptor);
	pixelFormatDescriptor.nVersion = 1;
	pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	pixelFormatDescriptor.cColorBits = 32;
	pixelFormatDescriptor.cDepthBits = 24;
	pixelFormatDescriptor.cAccumBits = 0;
	pixelFormatDescriptor.cStencilBits = 8;

	HWND windowHandle = (HWND)g_engine->m_window->GetHwnd();
	m_openGLDisplayContext = GetDC(windowHandle);

	int pixelFormatCode = ChoosePixelFormat(m_openGLDisplayContext, &pixelFormatDescriptor);
	GUARANTEE_OR_DIE(pixelFormatCode != 0, "ChoosePixelFormat failed");

	BOOL setPixelFormatResult = SetPixelFormat(m_openGLDisplayContext, pixelFormatCode, &pixelFormatDescriptor);
	GUARANTEE_OR_DIE(setPixelFormatResult == TRUE, "SetPixelFormat failed");

	m_openGLRenderingContext = wglCreateContext(m_openGLDisplayContext);
	GUARANTEE_OR_DIE(m_openGLRenderingContext != nullptr, "wglCreateContext failed");

	BOOL makeCurrentResult = wglMakeCurrent(m_openGLDisplayContext, m_openGLRenderingContext);
	GUARANTEE_OR_DIE(makeCurrentResult == TRUE, "wglMakeCurrent failed");

	IntVec2 client = g_engine->m_window->GetClientDimensions();
	glViewport(0, 0, client.x, client.y);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glClearDepth(1.0);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::DestroyRenderingContext()
{

	if (m_openGLRenderingContext != nullptr)
	{
		wglMakeCurrent(nullptr, nullptr);
		wglDeleteContext(m_openGLRenderingContext);
		m_openGLRenderingContext = nullptr;
	}

	if (m_openGLDisplayContext != nullptr)
	{
		HWND windowHandle = (HWND)g_engine->m_window->GetHwnd();
		ReleaseDC(windowHandle, m_openGLDisplayContext);
		m_openGLDisplayContext = nullptr;
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CreateDefaultOpenGLState()
{
	glViewport(0, 0, g_engine->m_window->GetClientDimensions().x, g_engine->m_window->GetClientDimensions().y);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glDepthMask(GL_TRUE);
	glClearDepth(1.0);

	glDisable(GL_CULL_FACE);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::ClearScreen(Rgba8 const& clearColor)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		glClearColor(clearColor.r / 255.f, clearColor.g / 255.f, clearColor.b / 255.f, clearColor.a / 255.f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
	if (m_renderType == RenderingType::DIRECTX11)
	{

		m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, m_depthStencilDSV);
		float colorAsFloats[4];
		clearColor.GetAsFloats(colorAsFloats);
		m_deviceContext->ClearRenderTargetView(m_renderTargetView, colorAsFloats);
		m_deviceContext->ClearDepthStencilView(m_depthStencilDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
	}
}

//------------------------------------------------------------------------------------------------
static void GLPerspective(float fovDegrees, float aspect, float zNear, float zFar)
{
	float fovRadians = ConvertDegreesToRadians(fovDegrees);
	float f = 1.0f / tanf(fovRadians * 0.5f);

	float m[16] = {};
	m[0] = f / aspect;
	m[5] = f;
	m[10] = (zFar + zNear) / (zNear - zFar);
	m[11] = -1.0f;
	m[14] = (2.0f * zFar * zNear) / (zNear - zFar);

	glMultMatrixf(m);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::BeginCamera(Camera const& camera)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		IntVec2 clientSize = g_engine->m_window->GetClientDimensions();
		AABB2 const& viewportBox = camera.GetViewport();

		int viewportX = (int)(viewportBox.m_mins.x * clientSize.x);
		int viewportY = (int)(viewportBox.m_mins.y * clientSize.y);
		int viewportW = (int)((viewportBox.m_maxs.x - viewportBox.m_mins.x) * clientSize.x);
		int viewportH = (int)((viewportBox.m_maxs.y - viewportBox.m_mins.y) * clientSize.y);

		glViewport(viewportX, viewportY, viewportW, viewportH);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		if (camera.GetCameraMode() == eMode_Orthographic)
		{
			glMatrixMode(GL_PROJECTION);
			glLoadIdentity();

			glOrtho(
				camera.GetOrthoBottomLeft().x,
				camera.GetOrthoTopRight().x,
				camera.GetOrthoBottomLeft().y,
				camera.GetOrthoTopRight().y,
				0.0,
				1.0
			);

			glMatrixMode(GL_MODELVIEW);
			glLoadIdentity();

			return;
		}

		if (camera.GetCameraMode() == eMode_Perspective)
		{
			glMatrixMode(GL_PROJECTION);
			glLoadIdentity();

			GLPerspective(
				camera.GetPerspectiveFOV(),
				camera.GetPerspectiveAspect(),
				camera.GetPerspectiveNear(),
				camera.GetPerspectiveFar()
			);

			glMatrixMode(GL_MODELVIEW);
			glLoadIdentity();

			Mat44 openGLCameraToRender(
				Vec3(0.f, 0.f, -1.f), // game +X forward -> OpenGL -Z
				Vec3(-1.f, 0.f, 0.f), // game +Y left    -> OpenGL -X
				Vec3(0.f, 1.f, 0.f), // game +Z up      -> OpenGL +Y
				Vec3(0.f, 0.f, 0.f)
			);

			Mat44 modelView = openGLCameraToRender;
			modelView.Append(camera.GetWorldToCameraTransform());

			glMultMatrixf(modelView.GetAsFloatArray());
			return;
		}
		return;
	}
	if (m_renderType == RenderingType::DIRECTX11)
	{
		CameraConstants cameraConstantStruct = {};
		cameraConstantStruct.WorldToCameraTransform = camera.GetWorldToCameraTransform();
		cameraConstantStruct.CameraToRenderTransform = camera.GetCameraToRenderTransform();
		cameraConstantStruct.RenderToClipTransform = camera.GetRenderToClipTransform();
		cameraConstantStruct.CameraPositionToWorld = camera.GetPosition();
		cameraConstantStruct.CameraConstantPadding = 0.f;

		CopyCPUToGPU(&cameraConstantStruct, sizeof(CameraConstants), m_cameraCBO);
		BindConstantBuffer(k_cameraConstantSlot, m_cameraCBO);

		IntVec2 clientSize = g_engine->m_window->GetClientDimensions();
		AABB2 const& viewportBox = camera.GetViewport();

		D3D11_VIEWPORT viewport = {};
		viewport.TopLeftX = viewportBox.m_mins.x * (float)clientSize.x;
		viewport.TopLeftY = viewportBox.m_mins.y * (float)clientSize.y;
		viewport.Width = (viewportBox.m_maxs.x - viewportBox.m_mins.x) * (float)clientSize.x;
		viewport.Height = (viewportBox.m_maxs.y - viewportBox.m_mins.y) * (float)clientSize.y;
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;
		m_deviceContext->RSSetViewports(1, &viewport);
	}

}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
{

}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		glBegin(GL_TRIANGLES);
		{
			for (int i = 0; i < numVertexes; i++)
			{
				Vertex const& vert = vertexes[i];
				glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);	// RGBA color as 4 unsigned bytes
				glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);					// UV texture coordinates as 2 floats
				glVertex3f(vert.m_position.x, vert.m_position.y, vert.m_position.z);		// 3D vertex position as 3 floats
			}
		}
		glEnd();	//GL_TRIANGLES
	}

	if (m_renderType == RenderingType::DIRECTX11)
	{
		unsigned int sizeInBytes = numVertexes * sizeof(Vertex);
		CopyCPUToGPU(vertexes, sizeInBytes, m_immediateVBO);
		m_deviceContext->IASetInputLayout(m_currentShader->m_inputLayout);
		m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		m_deviceContext->VSSetShader(m_currentShader->m_vertexShader, nullptr, 0);
		m_deviceContext->PSSetShader(m_currentShader->m_pixelShader, nullptr, 0);

		if ((int)m_desiredSamplerMode > 0 && (int)m_desiredSamplerMode <= (int)SamplerMode::COUNT)
		{
			m_samplerState = m_samplerStates[(int)m_desiredSamplerMode];
		}

		DrawVertexBuffer(m_immediateVBO, numVertexes);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, VertexPCUTBN const* vertexes)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		glBegin(GL_TRIANGLES);
		{
			for (int i = 0; i < numVertexes; i++)
			{
				VertexPCUTBN const& vert = vertexes[i];
				glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);	// RGBA color as 4 unsigned bytes
				glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);					// UV texture coordinates as 2 floats
				glVertex3f(vert.m_position.x, vert.m_position.y, vert.m_position.z);		// 3D vertex position as 3 floats
			}
		}
		glEnd();
	}
	if (m_renderType == RenderingType::DIRECTX11)
	{
		unsigned int sizeInBytes = numVertexes * sizeof(VertexPCUTBN);
		CopyCPUToGPU(vertexes, sizeInBytes, m_immediateVBO_PCUTBN);

		m_deviceContext->IASetInputLayout(m_currentShader->m_inputLayout);
		m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		m_deviceContext->VSSetShader(m_currentShader->m_vertexShader, nullptr, 0);
		m_deviceContext->PSSetShader(m_currentShader->m_pixelShader, nullptr, 0);

		ID3D11SamplerState* samplers[3] =
		{
			m_samplerState,
			m_samplerState,
			m_samplerState
		};
		m_deviceContext->PSSetSamplers(0, 3, samplers);

		DrawVertexBuffer(m_immediateVBO_PCUTBN, numVertexes);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData)
{
	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData, Stringf("CreateTextureFromData failed for \"%s\" - texelData was null!", name));
	GUARANTEE_OR_DIE(bytesPerTexel >= 3 && bytesPerTexel <= 4, Stringf("CreateTextureFromData failed for \"%s\" - unsupported BPP=%i (must be 3 or 4)", name, bytesPerTexel));
	GUARANTEE_OR_DIE(dimensions.x > 0 && dimensions.y > 0, Stringf("CreateTextureFromData failed for \"%s\" - illegal texture dimensions (%i x %i)", name, dimensions.x, dimensions.y));

	if (m_renderType == RenderingType::DIRECTX11)
	{
		Texture* newTexture = new Texture(dimensions, name);
		m_loadedTextures.push_back(newTexture);
		return newTexture;
	}

	if (m_renderType == RenderingType::OPENGL)
	{
		Texture* newTexture = new Texture();
		newTexture->m_name = name; // NOTE: m_name must be a std::string, otherwise it may point to temporary data!
		newTexture->m_dimensions = dimensions;

		// Enable OpenGL texturing
		glEnable(GL_TEXTURE_2D);

		// Tell OpenGL that our pixel data is single-byte aligned
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		// Ask OpenGL for an unused texName (ID number) to use for this texture
		glGenTextures(1, (GLuint*)&newTexture->m_textureID);

		// Tell OpenGL to bind (set) this as the currently active texture
		glBindTexture(GL_TEXTURE_2D, newTexture->m_textureID);

		// Set texture clamp vs. wrap (repeat) default settings
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // GL_CLAMP or GL_REPEAT
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // GL_CLAMP or GL_REPEAT

		// Set magnification (texel > pixel) and minification (texel < pixel) filters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // one of: GL_NEAREST, GL_LINEAR
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // one of: GL_NEAREST, GL_LINEAR, GL_NEAREST_MIPMAP_NEAREST, GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_LINEAR

		// Pick the appropriate OpenGL format (RGB or RGBA) for this texel data
		GLenum bufferFormat = GL_RGBA; // the format our source pixel data is in; any of: GL_RGB, GL_RGBA, GL_LUMINANCE, GL_LUMINANCE_ALPHA, ...
		if (bytesPerTexel == 3)
		{
			bufferFormat = GL_RGB;
		}
		GLenum internalFormat = bufferFormat; // the format we want the texture to be on the card; technically allows us to translate into a different texture format as we upload to OpenGL

		// Upload the image texel data (raw pixels bytes) to OpenGL under the currently-bound OpenGL texture ID
		glTexImage2D(			// Upload this pixel data to our new OpenGL texture
			GL_TEXTURE_2D,		// Creating this as a 2d texture
			0,					// Which mipmap level to use as the "root" (0 = the highest-quality, full-res image), if mip-maps are enabled
			internalFormat,		// Type of texel format we want OpenGL to use for this texture internally on the video card
			dimensions.x,		// Texel-width of image; for maximum compatibility, use 2^N + 2^B, where N is some integer in the range [3,11], and B is the border thickness [0,1]
			dimensions.y,		// Texel-height of image; for maximum compatibility, use 2^M + 2^B, where M is some integer in the range [3,11], and B is the border thickness [0,1]
			0,					// Border size, in texels (must be 0 or 1, recommend 0)
			bufferFormat,		// Pixel format describing the composition of the pixel data in buffer
			GL_UNSIGNED_BYTE,	// Pixel color components are unsigned bytes (one byte per color channel/component)
			texelData);		// Address of the actual pixel data bytes/buffer in system memory

		m_loadedTextures.push_back(newTexture);
		return newTexture;
	}

	ERROR_AND_DIE("Cannot create texture from data : invalid render type");
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::BindTexture(Texture* texture, int textureSlotNumber)
{
	if (texture == nullptr)
	{
		texture = m_defaultTexture;
	}

	if (m_renderType == RenderingType::OPENGL)
	{
		if (texture != nullptr)
		{
			glEnable(GL_TEXTURE_2D);
			glBindTexture(GL_TEXTURE_2D, texture->m_textureID);
		}
		else
		{
			glDisable(GL_TEXTURE_2D);
		}
		return;
	}

	if (m_renderType == RenderingType::DIRECTX11)
	{
		m_deviceContext->PSSetShaderResources(textureSlotNumber, 1, &texture->m_shaderResourceView);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::BindTextureByName(std::string textureName, int textureSlotNumber)
{
	if (m_normalTextureName == textureName)
	{
		m_deviceContext->PSSetShaderResources(textureSlotNumber, 1, &m_defaultNormalTexture->m_shaderResourceView);
	}
	else if (m_sgeTextureName == textureName)
	{
		m_deviceContext->PSSetShaderResources(textureSlotNumber, 1, &m_defaultSGETexture->m_shaderResourceView);
	}
	else if (m_missingTextureName == textureName)
	{
		m_deviceContext->PSSetShaderResources(textureSlotNumber, 1, &m_defaultMissingTexture->m_shaderResourceView);
	}
	else
	{
		m_deviceContext->PSSetShaderResources(textureSlotNumber, 1, &m_defaultTexture->m_shaderResourceView);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Texture* Renderer::GetTextureFromFileName(char const* fileDataPath, unsigned int mipLevels)
{
	for (Texture* texture : m_loadedTextures)
	{
		if (texture && texture->GetImageFilePath() == fileDataPath && texture->GetMipLevels() == mipLevels)
		{
			return texture;
		}
	}
	return nullptr;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromImage(const Image& image, unsigned int mipLevels)
{
	IntVec2 dimensions = image.GetDimensions();
	GUARANTEE_OR_DIE(dimensions.x > 0 && dimensions.y > 0, "Cannot create texture with invalid dimensions");
	unsigned int maxMipLevels = 1;
	int largestDimension = dimensions.x > dimensions.y ? dimensions.x : dimensions.y;
	while (largestDimension > 1)
	{
		largestDimension >>= 1;
		++maxMipLevels;
	}
	GUARANTEE_OR_DIE(mipLevels >= 1 && mipLevels <= maxMipLevels, "Requested mip level count exceeds texture dimensions or is zero");

	bool generateMips = mipLevels > 1;
	if (generateMips)
	{
		UINT formatSupport = 0;
		HRESULT supportResult = m_device->CheckFormatSupport(DXGI_FORMAT_R8G8B8A8_UNORM, &formatSupport);
		GUARANTEE_OR_DIE(SUCCEEDED(supportResult) && (formatSupport & D3D11_FORMAT_SUPPORT_MIP_AUTOGEN) != 0, "Texture format does not support automatic mip generation");
	}

	Texture* newTexture = new Texture(dimensions, image.GetImageFilePath());
	newTexture->m_mipLevels = mipLevels;

	D3D11_TEXTURE2D_DESC textureDesc = {};
	textureDesc.Width = dimensions.x;
	textureDesc.Height = dimensions.y;
	textureDesc.MipLevels = mipLevels;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.Usage = generateMips ? D3D11_USAGE_DEFAULT : D3D11_USAGE_IMMUTABLE;
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	if (generateMips)
	{
		textureDesc.BindFlags |= D3D11_BIND_RENDER_TARGET;
		textureDesc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
	}

	D3D11_SUBRESOURCE_DATA textureData = {};
	textureData.pSysMem = image.GetRawData();
	textureData.SysMemPitch = 4 * dimensions.x;
	HRESULT hr = m_device->CreateTexture2D(&textureDesc, generateMips ? nullptr : &textureData, &newTexture->m_texture);
	if (!SUCCEEDED(hr))
	{
		delete newTexture;
		ERROR_AND_DIE(Stringf("CreateTextureFromImage failed for image file %s.", std::string(image.GetImageFilePath()).c_str()));
	}
	if (generateMips)
	{
		m_deviceContext->UpdateSubresource(newTexture->m_texture, 0, nullptr, image.GetRawData(), textureData.SysMemPitch, 0);
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC resourceViewDesc = {};
	resourceViewDesc.Format = textureDesc.Format;
	resourceViewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	resourceViewDesc.Texture2D.MostDetailedMip = 0;
	resourceViewDesc.Texture2D.MipLevels = mipLevels;
	hr = m_device->CreateShaderResourceView(newTexture->m_texture, &resourceViewDesc, &newTexture->m_shaderResourceView);
	if (!SUCCEEDED(hr))
	{
		delete newTexture;
		ERROR_AND_DIE(Stringf("CreateShaderResourceView failed for image file %s.", std::string(image.GetImageFilePath()).c_str()));
	}
	if (generateMips)
	{
		m_deviceContext->GenerateMips(newTexture->m_shaderResourceView);
	}
	m_loadedTextures.push_back(newTexture);
	return newTexture;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::BindShader(Shader* shader)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		// Fixed-function OpenGL path for now.
		m_currentShader = shader;
		return;
	}

	if (shader == nullptr)
	{
		shader = m_defaultShader;
	}
	if (shader == nullptr)
	{
		ERROR_AND_DIE("No shader available to bind + default shader is missing");
	}

	m_currentShader = shader;

	if (m_renderType == RenderingType::DIRECTX11)
	{
		m_deviceContext->VSSetShader(shader->m_vertexShader, nullptr, 0);
		m_deviceContext->PSSetShader(shader->m_pixelShader, nullptr, 0);
		m_deviceContext->IASetInputLayout(shader->m_inputLayout);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Texture* Renderer::CreateOrGetTextureFromFile(char const* imageFilePath, unsigned int mipLevels)
{
	GUARANTEE_OR_DIE(mipLevels >= 1, "Mip level count must include at least the base level");
	GUARANTEE_OR_DIE(m_renderType != RenderingType::OPENGL || mipLevels == 1, "Automatic mip generation is currently supported only by DX11");
	Texture* existingTexture = GetTextureFromFileName(imageFilePath, mipLevels);
	if (existingTexture != nullptr)
	{
		return existingTexture;
	}

	// Never seen this texture before!  Let's load it.
	Texture* newTexture = CreateTextureFromFile(imageFilePath, mipLevels);
	return newTexture;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateOrGetBitmapFont(char const* fontFilePathWithoutExtension)
{
	std::string key = fontFilePathWithoutExtension;
	auto iterator = m_loadedFonts.find(key);
	if (iterator != m_loadedFonts.end())
	{
		return iterator->second;
	}

	BitmapFont* newFont = CreateBitmapFont(fontFilePathWithoutExtension);
	m_loadedFonts[key] = newFont;
	return newFont;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
VertexBuffer* Renderer::CreateVertexBuffer(const unsigned int size, unsigned int stride, [[maybe_unused]] char const* debugName)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		return new VertexBuffer(nullptr, size, stride);
	}

	// DX11
	VertexBuffer* vbo = new VertexBuffer(m_device, size, stride);

#if defined(ENGINE_DEBUG_RENDER)
	if (debugName)
	{
		vbo->m_debugName = debugName;
	}
	if (vbo && vbo->m_buffer)
	{
		SetD3D11ObjectName(vbo->m_buffer, vbo->m_debugName.c_str());
	}
#endif

	return vbo;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
IndexBuffer* Renderer::CreateIndexBuffer(unsigned int size, [[maybe_unused]] char const* debugName)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		IndexBuffer* ibo = new IndexBuffer(nullptr, size);
		ibo->Create();
		return ibo;
	}

	// DX11
	IndexBuffer* ibo = new IndexBuffer(m_device, size);

#if defined(ENGINE_DEBUG_RENDER)
	if (debugName)
	{
		ibo->m_debugName = debugName;
	}
	if (ibo && ibo->m_buffer)
	{
		SetD3D11ObjectName(ibo->m_buffer, ibo->m_debugName.c_str());
	}
#endif

	return ibo;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		GUARANTEE_OR_DIE(vbo != nullptr, "CopyCPUToGPU called with null OpenGL VertexBuffer");
		GUARANTEE_OR_DIE(data != nullptr, "CopyCPUToGPU called with null vertex data");

		vbo->m_size = size;
		vbo->m_cpuBuffer.resize(size);
		memcpy(vbo->m_cpuBuffer.data(), data, size);
		return;
	}

	if (vbo->m_size < size)
	{
		DX_SAFE_RELEASE(vbo->m_buffer);
		D3D11_BUFFER_DESC bufferDesc = {};
		bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		bufferDesc.ByteWidth = static_cast<UINT>(size); // sizeof(vertices);
		bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

		HRESULT hr = m_device->CreateBuffer(&bufferDesc, nullptr, &(vbo->m_buffer));
		if (!SUCCEEDED(hr))
		{
			ERROR_AND_DIE("Could not create vertex buffer");
		}
		vbo->m_size = size;
	}

	D3D11_MAPPED_SUBRESOURCE resource = {};
	HRESULT hr = m_deviceContext->Map(vbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map vertex buffer");
	}

	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(vbo->m_buffer, 0);

#if defined(ENGINE_DEBUG_RENDER)
	if (!vbo->m_debugName.empty() && vbo->m_buffer)
	{
		SetD3D11ObjectName(vbo->m_buffer, vbo->m_debugName.c_str());
	}
#endif
}

//------------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(void const* data, unsigned int size, IndexBuffer* ibo)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		GUARANTEE_OR_DIE(ibo != nullptr, "CopyCPUToGPU called with null OpenGL IndexBuffer");
		GUARANTEE_OR_DIE(data != nullptr, "CopyCPUToGPU called with null index data");
		GUARANTEE_OR_DIE((size % sizeof(unsigned int)) == 0, "OpenGL index buffer size must be multiple of unsigned int");

		ibo->m_size = size;

		unsigned int indexCount = size / sizeof(unsigned int);
		ibo->m_cpuIndex.resize(indexCount);
		memcpy(ibo->m_cpuIndex.data(), data, size);
		return;
	}


	DX_SAFE_RELEASE(ibo->m_buffer);
	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = static_cast<UINT>(size); // sizeof(vertices);
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer(&bufferDesc, nullptr, &(ibo->m_buffer));
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create vertex buffer");
	}
	ibo->m_size = size;

	D3D11_MAPPED_SUBRESOURCE resource;
	hr = m_deviceContext->Map(ibo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	GUARANTEE_OR_DIE(SUCCEEDED(hr), "Failed to map index buffer");

	memcpy(resource.pData, data, size);

	m_deviceContext->Unmap(ibo->m_buffer, 0);

#if defined(ENGINE_DEBUG_RENDER)
	if (!ibo->m_debugName.empty() && ibo->m_buffer)
	{
		SetD3D11ObjectName(ibo->m_buffer, ibo->m_debugName.c_str());
	}
#endif
}

//------------------------------------------------------------------------------------------------
void Renderer::BindIndexBuffer(IndexBuffer* ibo)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		return;
	}

	if (!ibo || !ibo->m_buffer)
	{
		return;
	}

	m_deviceContext->IASetIndexBuffer(ibo->m_buffer, DXGI_FORMAT_R32_UINT, 0);
}

//------------------------------------------------------------------------------------------------
void Renderer::DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		GUARANTEE_OR_DIE(vbo != nullptr, "OpenGL DrawIndexedVertexBuffer called with null VertexBuffer");
		GUARANTEE_OR_DIE(ibo != nullptr, "OpenGL DrawIndexedVertexBuffer called with null IndexBuffer");
		GUARANTEE_OR_DIE(!vbo->m_cpuBuffer.empty(), "OpenGL VertexBuffer has no CPU data");
		GUARANTEE_OR_DIE(!ibo->m_cpuIndex.empty(), "OpenGL IndexBuffer has no CPU data");

		ApplyOpenGLStatesIfChanged();

		unsigned int actualIndexCount = indexCount;
		if (actualIndexCount > (unsigned int)ibo->m_cpuIndex.size())
		{
			actualIndexCount = (unsigned int)ibo->m_cpuIndex.size();
		}

		if (vbo->m_stride == sizeof(Vertex))
		{
			Vertex const* verts = reinterpret_cast<Vertex const*>(vbo->m_cpuBuffer.data());

			glBegin(GL_TRIANGLES);
			for (unsigned int i = 0; i < actualIndexCount; ++i)
			{
				unsigned int vertexIndex = ibo->m_cpuIndex[i];
				Vertex const& vert = verts[vertexIndex];

				glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);
				glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);
				glVertex3f(vert.m_position.x, vert.m_position.y, vert.m_position.z);
			}
			glEnd();

			return;
		}

		if (vbo->m_stride == sizeof(VertexPCUTBN))
		{
			VertexPCUTBN const* verts = reinterpret_cast<VertexPCUTBN const*>(vbo->m_cpuBuffer.data());

			glBegin(GL_TRIANGLES);
			for (unsigned int i = 0; i < actualIndexCount; ++i)
			{
				unsigned int vertexIndex = ibo->m_cpuIndex[i];
				VertexPCUTBN const& vert = verts[vertexIndex];

				glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);
				glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);
				glVertex3f(vert.m_position.x, vert.m_position.y, vert.m_position.z);
			}
			glEnd();

			return;
		}

		ERROR_AND_DIE("OpenGL DrawIndexedVertexBuffer unsupported vertex stride");
	}

	SetStatesIfChanged();
	BindVertexBuffer(vbo);
	BindIndexBuffer(ibo);
	m_deviceContext->DrawIndexed(indexCount, 0, 0);
}

//------------------------------------------------------------------------------------------------
void Renderer::BindVertexBuffer(VertexBuffer* vbo)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		return;
	}

	UINT stride = vbo->m_stride;
	UINT offset = 0;
	ID3D11Buffer* buffer = vbo->m_buffer;
	m_deviceContext->IASetVertexBuffers(0, 1, &buffer, &stride, &offset);
}

//------------------------------------------------------------------------------------------------
void Renderer::DrawVertexBuffer(VertexBuffer* vbo, unsigned int vertexCount)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		if (vbo->m_stride == sizeof(Vertex))
		{
			DrawVertexArray(vertexCount, reinterpret_cast<Vertex const*>(vbo->m_cpuBuffer.data()));
			return;
		}

		if (vbo->m_stride == sizeof(VertexPCUTBN))
		{
			DrawVertexArray(vertexCount, reinterpret_cast<VertexPCUTBN const*>(vbo->m_cpuBuffer.data()));
			return;
		}

		ERROR_AND_DIE("OpenGL DrawVertexBuffer unsupported vertex stride");
	}

	SetStatesIfChanged();
	BindVertexBuffer(vbo);
	m_deviceContext->Draw(vertexCount, 0);
}

//------------------------------------------------------------------------------------------------
ConstantBuffer* Renderer::CreateConstantBuffer(const unsigned int size)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		return new ConstantBuffer(size);
	}

	ID3D11Buffer* buffer = nullptr;
	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = (UINT)size;
	bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer(&bufferDesc, nullptr, &buffer);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create constant buffer");
	}

	ConstantBuffer* cbo = new ConstantBuffer(size);
	cbo->m_buffer = buffer;
	return cbo;
}

//------------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(const void* data, unsigned int size, ConstantBuffer* cbo)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		UNUSED(data);
		UNUSED(size);
		UNUSED(cbo);
		return;
	}

	GUARANTEE_OR_DIE(m_deviceContext != nullptr, "CopyCPUToGPU ConstantBuffer called with null D3D11 device context");
	GUARANTEE_OR_DIE(cbo != nullptr, "CopyCPUToGPU ConstantBuffer called with null ConstantBuffer");
	GUARANTEE_OR_DIE(cbo->m_buffer != nullptr, "CopyCPUToGPU ConstantBuffer called with null D3D11 buffer");


	D3D11_MAPPED_SUBRESOURCE resource = {};
	HRESULT hr = m_deviceContext->Map(cbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map vertex buffer");
	}

	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(cbo->m_buffer, 0);
}

//------------------------------------------------------------------------------------------------
void Renderer::BindConstantBuffer(int slot, ConstantBuffer* cbo)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		UNUSED(slot);
		UNUSED(cbo);
		return;
	}

	m_deviceContext->VSSetConstantBuffers(slot, 1, &cbo->m_buffer);
	m_deviceContext->PSSetConstantBuffers(slot, 1, &cbo->m_buffer);
}


//------------------------------------------------------------------------------------------------
void Renderer::SetDX11Modes(RasterizerMode rasterizerMode, BlendMode blendMode, SamplerMode samplerMode, DepthMode depthMode)
{
	SetRasterizerMode(rasterizerMode);
	SetBlendMode(blendMode);
	SetSamplerMode(samplerMode);
	SetDepthMode(depthMode);
	SetStatesIfChanged();
}

//------------------------------------------------------------------------------------------------
void Renderer::SetBindings(Texture* texture, Shader* shader)
{
	BindTexture(texture);
	BindShader(shader);
}

//------------------------------------------------------------------------------------------------
void Renderer::SetStatesIfChanged()
{
	if (m_renderType == RenderingType::OPENGL)
	{
		ApplyOpenGLStatesIfChanged();
		return;
	}

	float blendFactor[4] = { 0.f, 0.f, 0.f, 0.f };
	UINT sampleMask = 0xffffffff;

	// --- Desired blend
	ID3D11BlendState* desiredBlend = nullptr;
	if ((int)m_desiredBlendMode >= 0 && (int)m_desiredBlendMode < (int)BlendMode::BLEND_STATES)
	{
		desiredBlend = m_blendStates[(int)m_desiredBlendMode];
	}
	m_blendState = desiredBlend;
	m_deviceContext->OMSetBlendState(m_blendState, blendFactor, sampleMask);

	// --- Depth stencil state
	ID3D11DepthStencilState* desiredStencilState = m_depthStencilStates[(int)m_desiredDepthMode];

	if ((int)m_desiredDepthMode >= 0 && (int)m_desiredDepthMode < (int)DepthMode::COUNT)
	{
		desiredStencilState = m_depthStencilStates[(int)m_desiredDepthMode];
	}

	GUARANTEE_OR_DIE(desiredStencilState != nullptr, "Requested depth mode has no created DSV state");
	m_deviceContext->OMSetDepthStencilState(desiredStencilState, 0);

	ID3D11RasterizerState* desiredRasterizerState = nullptr;
	if ((int)m_desiredRasterizerMode >= 0 && (int)m_desiredRasterizerMode < (int)RasterizerMode::COUNT)
	{
		desiredRasterizerState = m_rasterizerStates[(int)m_desiredRasterizerMode];
	}

	GUARANTEE_OR_DIE(desiredRasterizerState != nullptr, "Requested rasterizer mode has no created rasterizer state");

	m_rasterizerState = desiredRasterizerState;
	m_deviceContext->RSSetState(m_rasterizerState);

	// --- Sampler State
	ID3D11SamplerState* desiredSamplerState = nullptr;
	if ((int)m_desiredSamplerMode >= 0 && (int)m_desiredSamplerMode < (int)SamplerMode::COUNT)
	{
		desiredSamplerState = m_samplerStates[(int)m_desiredSamplerMode];
	}

	GUARANTEE_OR_DIE(desiredSamplerState != nullptr, "Requested sampler mode has no created sampler state");
	m_samplerState = desiredSamplerState;

	ID3D11SamplerState* samplers[3] =
	{
		m_samplerState,
		m_samplerState,
		m_samplerState
	};
	m_deviceContext->PSSetSamplers(0, 3, samplers);

#if defined(ENGINE_DEBUG_RENDER)
	ID3D11DepthStencilState* cur = nullptr;
	UINT ref = 0;
	m_deviceContext->OMGetDepthStencilState(&cur, &ref);
	GUARANTEE_OR_DIE(cur != nullptr, "Depth stencil state is still NULL after SetStatesIfChanged()");
	cur->Release();
#endif
}

//------------------------------------------------------------------------------------------------
void Renderer::ApplyOpenGLStatesIfChanged()
{
	SetBlendMode(m_desiredBlendMode);
	SetDepthMode(m_desiredDepthMode);
	SetRasterizerMode(m_desiredRasterizerMode);
	SetSamplerMode(m_desiredSamplerMode);
}

//------------------------------------------------------------------------------------------------
void Renderer::SetSamplerMode(SamplerMode samplerMode, int samplerSlot)
{
	m_desiredSamplerMode = samplerMode;

	if (m_renderType != RenderingType::OPENGL)
	{
		return;
	}

	switch (samplerMode)
	{
		case SamplerMode::POINT_CLAMP:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
			m_deviceContext->PSSetSamplers(samplerSlot, 1, &m_samplerState);
			break;

		case SamplerMode::BILINEAR_WRAP:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
			m_deviceContext->PSSetSamplers(samplerSlot, 1, &m_samplerState);
			break;

		default:
			ERROR_AND_DIE("Unknown SamplerMode");
	}
}

//------------------------------------------------------------------------------------------------
void Renderer::SetRasterizerMode(RasterizerMode rasterizerMode)
{
	m_desiredRasterizerMode = rasterizerMode;

	if (m_renderType != RenderingType::OPENGL)
	{
		return;
	}

	switch (rasterizerMode)
	{
		case RasterizerMode::SOLID_CULL_NONE:
			glDisable(GL_CULL_FACE);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			break;

		case RasterizerMode::SOLID_CULL_BACK:
			glEnable(GL_CULL_FACE);
			glCullFace(GL_BACK);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			break;

		case RasterizerMode::SOLID_CULL_FRONT:
			glEnable(GL_CULL_FACE);
			glCullFace(GL_FRONT);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			break;

		case RasterizerMode::WIREFRAME_CULL_NONE:
			glDisable(GL_CULL_FACE);
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			break;

		case RasterizerMode::WIREFRAME_CULL_BACK:
			glEnable(GL_CULL_FACE);
			glCullFace(GL_BACK);
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			break;

		default:
			ERROR_AND_DIE("Unknown RasterizerMode");
	}
}

//------------------------------------------------------------------------------------------------
void Renderer::SetDepthMode(DepthMode depthMode)
{
	m_desiredDepthMode = depthMode;

	if (m_renderType != RenderingType::OPENGL)	return;

	switch (depthMode)
	{
		case DepthMode::DISABLED:
			glDisable(GL_DEPTH_TEST);
			glDepthMask(GL_FALSE);
			break;

		case DepthMode::READ_ONLY_ALWAYS:
			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_ALWAYS);
			glDepthMask(GL_FALSE);
			break;

		case DepthMode::READ_ONLY_LESS_EQUAL:
			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			glDepthMask(GL_FALSE);
			break;

		case DepthMode::READ_WRITE_LESS_EQUAL:
			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			glDepthMask(GL_TRUE);
			break;

		default:
			ERROR_AND_DIE("Unknown DepthMode");
	}
}

//------------------------------------------------------------------------------------------------
void Renderer::SetCameraConstants(Mat44 worldToCameraTransform, Mat44 cameraToRenderTransform, Mat44 renderToClipTransform, Vec3 cameraPositionToWorld, float cameraConstantPadding)
{
	if (m_renderType == RenderingType::OPENGL)	return;

	m_cameraConstants.WorldToCameraTransform = worldToCameraTransform;
	m_cameraConstants.CameraToRenderTransform = cameraToRenderTransform;
	m_cameraConstants.RenderToClipTransform = renderToClipTransform;
	m_cameraConstants.CameraPositionToWorld = cameraPositionToWorld;
	m_cameraConstants.CameraConstantPadding = cameraConstantPadding;

	CopyCPUToGPU(&m_cameraConstants, sizeof(CameraConstants), m_cameraCBO);
	BindConstantBuffer(k_cameraConstantSlot, m_cameraCBO);
}

//------------------------------------------------------------------------------------------------
void Renderer::ClearDepth()
{
	if (m_renderType == RenderingType::OPENGL)
	{
		glClear(GL_DEPTH_BUFFER_BIT);
		return;
	}

	if (m_renderType == RenderingType::DIRECTX11)
	{
		m_deviceContext->ClearDepthStencilView(m_depthStencilDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
	}
}

//------------------------------------------------------------------------------------------------
void Renderer::SetModelConstants(const Mat44& modelToWorldTransform, const Rgba8& modelColor)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		// Temporary fixed-function path.
		// Model transforms/colors are currently applied per-vertex or ignored.
		UNUSED(modelToWorldTransform);
		UNUSED(modelColor);
		return;
	}


	ModelConstants modelConstants = {};
	modelConstants.ModelToWorldTransform = modelToWorldTransform;

	modelConstants.ModelColor[0] = (float)modelColor.r / 255.f;
	modelConstants.ModelColor[1] = (float)modelColor.g / 255.f;
	modelConstants.ModelColor[2] = (float)modelColor.b / 255.f;
	modelConstants.ModelColor[3] = (float)modelColor.a / 255.f;


	CopyCPUToGPU(&modelConstants, sizeof(modelConstants), m_modelCBO);
	BindConstantBuffer(k_modelConstantSlot, m_modelCBO);
}

//------------------------------------------------------------------------------------------------
void Renderer::SetLightConstants(LightConstants const& lightConstants)
{
	m_lightConstants = lightConstants;

	if (m_renderType == RenderingType::OPENGL)
	{
		return;
	}

	CopyCPUToGPU(&m_lightConstants, sizeof(LightConstants), m_lightCBO);
	BindConstantBuffer(k_lightConstantSlot, m_lightCBO);
}

//------------------------------------------------------------------------------------------------
void Renderer::SetPerFrameConstants(float floatTime, int debugInt, float debugFloat, float padding)
{
	m_perFrameConstants.c_debugFloat = floatTime;
	m_perFrameConstants.c_debugInt = debugInt;
	m_perFrameConstants.c_debugFloat = debugFloat;
	m_perFrameConstants.PADDING = padding;

	if (m_renderType == RenderingType::OPENGL)
	{
		return;
	}

	CopyCPUToGPU(&m_perFrameConstants, sizeof(PerFrameConstants), m_perFrameCBO);
	BindConstantBuffer(k_perFrameConstantSlot, m_perFrameCBO);
}

//------------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateBitmapFont(char const* fontFilePathWithoutExtension)
{
	std::string base = fontFilePathWithoutExtension;

	std::string texturePath = base + ".png";
	std::string xmlPath = base + ".xml";

	Texture* texture = CreateOrGetTextureFromFile(texturePath.c_str());

	BitmapFont* font = new BitmapFont(fontFilePathWithoutExtension, *texture);

	return font;
}

//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromFile(char const* imageFilePath, unsigned int mipLevels)
{
	if (m_renderType == RenderingType::OPENGL)
	{
		IntVec2 dimensions = IntVec2::ZERO;		// This will be filled in for us to indicate image width & height
		int bytesPerTexel = 0;					// ...and how many color components the image had (e.g. 3=RGB=24bit, 4=RGBA=32bit)

		// Load (and decompress) the image RGB(A) bytes from a file on disk into a memory buffer (array of bytes)
		stbi_set_flip_vertically_on_load(1); // We prefer uvTexCoords has origin (0,0) at BOTTOM LEFT
		unsigned char* texelData = stbi_load(imageFilePath, &dimensions.x, &dimensions.y, &bytesPerTexel, 0);

		// Check if the load was successful
		GUARANTEE_OR_DIE(texelData, Stringf("Failed to load image \"%s\"", imageFilePath));

		Texture* newTexture = CreateTextureFromData(imageFilePath, dimensions, bytesPerTexel, texelData);

		// Free the raw image texel data now that we've sent a copy of it down to the GPU to be stored in video memory
		stbi_image_free(texelData);

		return newTexture;
	}
	if (m_renderType == RenderingType::DIRECTX11)
	{
		Image image(imageFilePath);
		Texture* newTexture = CreateTextureFromImage(image, mipLevels);
		return newTexture;
	}

	ERROR_AND_DIE("Cannot create texture from file: Rendering Type is invalid");
}

//------------------------------------------------------------------------------------------------
void Renderer::SetBlendMode(BlendMode blendMode)
{
	m_desiredBlendMode = blendMode;

	if (m_renderType == RenderingType::OPENGL)
	{
		switch (blendMode)
		{
			case BlendMode::OPAQUE:
				glDisable(GL_BLEND);
				break;

			case BlendMode::ALPHA:
				glEnable(GL_BLEND);
				glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
				break;

			case BlendMode::ADDITIVE:
				glEnable(GL_BLEND);
				glBlendFunc(GL_SRC_ALPHA, GL_ONE);
				break;

			default:
				ERROR_AND_DIE("Unknown BlendMode");
		}
	}
}

//------------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader(char const* shaderName, char const* shaderSource, VertexType vertexType)
{
	// Create a new shader config and create a new shader with it.
	ShaderConfig config;
	config.m_name = shaderName;
	Shader* shader = new Shader(config);

	if (m_renderType == RenderingType::OPENGL)
	{
		m_loadedShaders.push_back(shader);
		return shader;
	}
	if (m_renderType == RenderingType::DIRECTX11)
	{
		if (!m_device)
		{
			delete shader;
			ERROR_AND_DIE("CreateShader called before device exists");
		}

		// Call CompileShaderToByteCode, passing a local std::vector of bytes, the hard-coded shader source, with the other parameters set to compile it as a vertex shader.
		std::vector<unsigned char> vsByteCode;
		if (!CompileShaderToByteCode(vsByteCode, shaderName, shaderSource, config.m_vertexEntryPoint.c_str(), "vs_5_0"))
		{
			delete shader;
			return nullptr;
		}

		// Create a vertex shader by calling CreateVertexShader, using the vector of bytes instead of a blob.
		HRESULT hr = m_device->CreateVertexShader(vsByteCode.data(), vsByteCode.size(), nullptr, &shader->m_vertexShader);
		if (!SUCCEEDED(hr))
		{
			delete shader;
			ERROR_AND_DIE("Failed to create vertex shader");
		}

		// Call CompileShaderToByteCode again, passing a local std::vector of bytes, the hard-coded shader source, but with the other parameters set to compile it as a pixel shader.
		std::vector<unsigned char> psByteCode;
		if (!CompileShaderToByteCode(psByteCode, shaderName, shaderSource, config.m_pixelEntryPoint.c_str(), "ps_5_0"))
		{
			delete shader;
			return nullptr;
		}

		// Create a pixel shader by calling CreatePixelShader, using the vector of bytes instead of a blob.
		hr = m_device->CreatePixelShader(psByteCode.data(), psByteCode.size(), nullptr, &shader->m_pixelShader);
		if (!SUCCEEDED(hr))
		{
			delete shader;
			ERROR_AND_DIE("Failed to create pixel shader");
		}

		// Create an input layout and store it on the new shader we created
		if (vertexType == Vertex_PCU)
		{
			D3D11_INPUT_ELEMENT_DESC inputElementDesc[] =
			{
				// IMPORTANT: MUST MATCH WITH CONSTANT BUFFERS (SEE DEFAULTSHADER.HLSL FOR NAMING CONVENTIONS FOR "POSITION", "COLOR", AND "TEXCOORD")
				{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			};

			UINT numElements = ARRAYSIZE(inputElementDesc);
			hr = m_device->CreateInputLayout(inputElementDesc, numElements, vsByteCode.data(), vsByteCode.size(), &shader->m_inputLayout);
			if (!SUCCEEDED(hr))
			{
				delete shader;
				ERROR_AND_DIE("Failed to create input layout for VertexPCU");
			}
		}
		else if (vertexType == Vertex_PCUTBN)
		{
			D3D11_INPUT_ELEMENT_DESC inputElementDesc[] =
			{
				// IMPORTANT: MUST MATCH WITH CONSTANT BUFFERS (SEE DIFFUSE.HLSL FOR NAMING CONVENTIONS)
				{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"BITANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			};

			UINT numElements = ARRAYSIZE(inputElementDesc);
			hr = m_device->CreateInputLayout(inputElementDesc, numElements, vsByteCode.data(), vsByteCode.size(), &shader->m_inputLayout);
			if (!SUCCEEDED(hr))
			{
				delete shader;
				ERROR_AND_DIE("Failed to create input layout for VertexPCUTBN");
			}
		}
		else
		{
			ERROR_AND_DIE("Invalid vertex type: Must be VERTEX_PCU or VERTEX_PCUTBN");
		}

		// Add the newly created shader to our cache and return it.
		m_loadedShaders.push_back(shader);
		return shader;
	}

	// If not OPENGL or DX11, default to just pushing the shader
	m_loadedShaders.push_back(shader);
	return shader;
}

//------------------------------------------------------------------------------------------------
bool Renderer::CompileShaderToByteCode(std::vector<unsigned char>& outByteCode, char const* name, char const* source, char const* entryPoint, char const* target)
{
	DWORD shaderFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3;
#if defined(ENGINE_DEBUG_RENDER)
	shaderFlags = D3DCOMPILE_DEBUG;
	shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
	shaderFlags |= D3DCOMPILE_WARNINGS_ARE_ERRORS;
#endif

	ID3DBlob* shaderBlob = nullptr;
	ID3DBlob* errorBlob = nullptr;

	HRESULT hr = D3DCompile(source, strlen(source), name, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryPoint, target, shaderFlags, 0, &shaderBlob, &errorBlob);
	if (!SUCCEEDED(hr))
	{
		if (errorBlob != NULL)
		{
			DebuggerPrintf((char*)errorBlob->GetBufferPointer());
			ERROR_RECOVERABLE(Stringf("Error when loading shader: %s\n%s", name, (char*)errorBlob->GetBufferPointer()));
			errorBlob->Release();
		}
		return false;
	}

	outByteCode.resize(shaderBlob->GetBufferSize());
	memcpy(outByteCode.data(), shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize());
	shaderBlob->Release();
	return true;
}

//------------------------------------------------------------------------------------------------
ID3D11Device* Renderer::GetDevice() const
{
	return m_device;
}

//------------------------------------------------------------------------------------------------
ID3D11DeviceContext* Renderer::GetDeviceContext() const
{
	return m_deviceContext;
}
