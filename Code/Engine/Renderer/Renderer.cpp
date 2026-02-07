//#pragma comment(lib, "opengl32.lib")
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/DefaultShader.hpp"

#include "ThirdParty/stb/stb_image.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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

HGLRC g_openGLRenderingContext = nullptr;

#include <vector>

//-----------------------------------------------------------------------------------------------
struct CameraConstants
{
	float OrthoMinX = 0.f;
	float OrthoMinY = 0.f;
	float OrthoMinZ = 0.f;
	float OrthoMaxX = 0.f;
	float OrthoMaxY = 0.f;
	float OrthoMaxZ = 0.f;
	float pad0 = 0.f;
	float pad1 = 0.f;
};

//-----------------------------------------------------------------------------------------------
static const int k_cameraConstantSlot = 2;

//-----------------------------------------------------------------------------------------------
Renderer::Renderer(RendererConfig const& config)
	:m_config(config)
{
}

//-----------------------------------------------------------------------------------------------
Renderer::~Renderer()
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::Startup()
{
	// CreateRenderingContext();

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
	hr = D3D11CreateDeviceAndSwapChain(
		nullptr, D3D_DRIVER_TYPE_HARDWARE, NULL, deviceFlags,
		nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc,
		&m_swapChain, &m_device, nullptr, &m_deviceContext);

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

	m_immediateVBO = CreateVertexBuffer(sizeof(Vertex), sizeof(Vertex));

	D3D11_RASTERIZER_DESC rasterizerDesc = {};
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = false;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rastersizerState);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state.");
	}

	m_deviceContext->RSSetState(m_rastersizerState);

	m_defaultShader = CreateShader("Default", g_defaultShaderSource);
	GUARANTEE_OR_DIE(m_defaultShader, "Failed to create default shader");
	m_currentShader = m_defaultShader;
	BindShader(m_currentShader);

	m_cameraCBO = CreateConstantBuffer(sizeof(CameraConstants));

	// OPAQUE STATE
	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	
	// ALPHA STATE - Change SrcBlend and DestBlend
	// blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	// blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;

	// ADDITIVE STATE - Change SrcBlend and DestBlend
	// blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	// blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;

	hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int)(BlendMode::ALPHA)]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateBlendState for BlendMode::A failed")
	}

	Image defaultImage(IntVec2(2, 2), Rgba8::WHITE);
	m_defaultTexture = CreateTextureFromImage(defaultImage);
	BindTexture(nullptr);

	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	
	// Change the following to create a bilinear wrap sampler state
	// samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	// samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	// samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	// samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;

	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)SamplerMode::POINT_CLAMP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateSamplerState for SamplerMode::POINT_CLAMP failed");
	}

	// Backwards Compatibility - SD1
	m_desiredBlendMode = BlendMode::ALPHA;
	m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	
	m_blendState = m_blendStates[(int)m_desiredBlendMode];
	m_samplerState = m_samplerStates[(int)m_desiredSamplerMode];
}

//-----------------------------------------------------------------------------------------------+-
void Renderer::Shutdown()
{
	if (m_deviceContext)
	{
		m_deviceContext->OMSetRenderTargets(0, nullptr, nullptr);
		m_deviceContext->RSSetState(nullptr);
		m_deviceContext->VSSetShader(nullptr, nullptr, 0);
		m_deviceContext->PSSetShader(nullptr, nullptr, 0);
		m_deviceContext->IASetInputLayout(nullptr);
		m_deviceContext->IASetVertexBuffers(0, 0, nullptr, nullptr, nullptr);
		m_deviceContext->ClearState();
		m_deviceContext->Flush();
	} 
	delete m_immediateVBO;
	m_immediateVBO = nullptr;

	for (Shader* shader : m_loadedShaders)
	{
		delete shader;
		shader = nullptr;
	}
	m_loadedShaders.clear();

	for (Texture* texture : m_loadedTextures)
	{
		delete texture;
	}
	m_loadedTextures.clear();

	if (m_cameraCBO)
	{
		delete m_cameraCBO;
		m_cameraCBO = nullptr;
	}
	
	for (int i = 0; i < (int)BlendMode::BLEND_STATES; i++)
	{
		DX_SAFE_RELEASE(m_blendStates[i]);
	}

	for (int i = 0; i < (int)SamplerMode::COUNT; i++)
	{
		DX_SAFE_RELEASE(m_samplerStates[i]);
	}

	// Release DirectX objects
	DX_SAFE_RELEASE(m_rastersizerState);
	DX_SAFE_RELEASE(m_renderTargetView);
	DX_SAFE_RELEASE(m_swapChain);

	DX_SAFE_RELEASE(m_deviceContext);

#if defined(ENGINE_DEBUG_RENDER)
	if (m_device)
	{
		ID3D11Debug* d3dDebug = nullptr;
		if (SUCCEEDED(m_device->QueryInterface(__uuidof(ID3D11Debug), (void**)&d3dDebug)))
		{
			// D3D11_RLDO_DETAIL gives detailed report to the debug output
			d3dDebug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
			d3dDebug->Release();
		}
	}
#endif
	DX_SAFE_RELEASE(m_device);

//#if defined(ENGINE_DEBUG_RENDER)
//	((IDXGIDebug*)m_dxgiDebug)->ReportLiveObjects(
//		DXGI_DEBUG_ALL,
//		(DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL)
//	);
//
//	((IDXGIDebug*)m_dxgiDebug)->Release();
//	m_dxgiDebug = nullptr;
//
//	::FreeLibrary((HMODULE)m_dxgiDebugModule);
//	m_dxgiDebugModule = nullptr;
//#endif
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, nullptr);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	// Swap buffers A and B; A being the completed render while B draws the next render for the next frame
	// HDC displayDeviceContext = reinterpret_cast<HDC>(g_engine->m_window->m_displayDeviceContext);
	// SwapBuffers(displayDeviceContext);

	HRESULT hr = m_swapChain->Present(1, 0);
	if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET)
	{
		ERROR_AND_DIE("Device has been lost, application will now terminate");
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateRenderingContext()
{
	// Creates an OpenGL rendering context (RC) and binds it to the current window's device context (DC)
	PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	memset(&pixelFormatDescriptor, 0, sizeof(pixelFormatDescriptor));
	pixelFormatDescriptor.nSize = sizeof(pixelFormatDescriptor);
	pixelFormatDescriptor.nVersion = 1;
	pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	pixelFormatDescriptor.cColorBits = 24;
	pixelFormatDescriptor.cDepthBits = 24;
	pixelFormatDescriptor.cAccumBits = 0;
	pixelFormatDescriptor.cStencilBits = 8;

	HWND windowHandle = GetActiveWindow();
	HDC displayDeviceContext = GetDC(windowHandle);

	int pixelFormatCode = ChoosePixelFormat(displayDeviceContext, &pixelFormatDescriptor);
	SetPixelFormat(displayDeviceContext, pixelFormatCode, &pixelFormatDescriptor);
	g_openGLRenderingContext = wglCreateContext(displayDeviceContext);
	wglMakeCurrent(displayDeviceContext, g_openGLRenderingContext);

	// #SD1ToDo: move all OpenGL functions (including those below) to Renderer.cpp (only!)
	//glEnable(GL_BLEND);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

//-----------------------------------------------------------------------------------------------
void Renderer::ClearScreen(Rgba8 const& clearColor)
{
	//glClearColor(clearColor.r / 255.f, clearColor.g / 255.f, clearColor.b / 255.f, clearColor.a / 255.f);
	//glClear(GL_COLOR_BUFFER_BIT);

	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, nullptr);
	float colorAsFloats[4];
	clearColor.GetAsFloats(colorAsFloats);
	m_deviceContext->ClearRenderTargetView(m_renderTargetView, colorAsFloats);
	
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera(Camera const& camera)
{
	//glLoadIdentity();
	//glOrtho(camera.GetOrthoBottomLeft().x, camera.GetOrthoTopRight().x, camera.GetOrthoBottomLeft().y, camera.GetOrthoTopRight().y, 0.0, 1.0);
	
	Vec2 bottomLeft = camera.GetOrthoBottomLeft();
	Vec2 topRight = camera.GetOrthoTopRight();
	Vec2 dimensions = topRight - bottomLeft;

	CameraConstants cameraConstantStruct;
	cameraConstantStruct.OrthoMinX = bottomLeft.x;
	cameraConstantStruct.OrthoMinY = bottomLeft.y;
	cameraConstantStruct.OrthoMinZ = 0.f;
	cameraConstantStruct.OrthoMaxX = topRight.x;
	cameraConstantStruct.OrthoMaxY = topRight.y;
	cameraConstantStruct.OrthoMaxZ = 1.f;

	CopyCPUToGPU(&cameraConstantStruct, sizeof(CameraConstants), m_cameraCBO);
	BindConstantBuffer(k_cameraConstantSlot, m_cameraCBO);

	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;
	viewport.Width = (float)g_engine->m_window->GetClientDimensions().x;
	viewport.Height = (float)g_engine->m_window->GetClientDimensions().y;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;
	m_deviceContext->RSSetViewports(1, &viewport);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes)
{
	// glBegin(GL_TRIANGLES);
	// {
	// 	for (int i = 0; i < numVertexes; i++)
	// 	{
	// 		Vertex const& vert = vertexes[i];
	// 		glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);	// RGBA color as 4 unsigned bytes
	// 		glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);					// UV texture coordinates as 2 floats
	// 		glVertex2f(vert.m_position.x, vert.m_position.y);						// 3D vertex position as 3 floats
	// 	}
	// }
	// glEnd();	//GL_TRIANGLES
	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, nullptr);


	unsigned int sizeInBytes = numVertexes * sizeof(Vertex);
	CopyCPUToGPU(vertexes, sizeInBytes, m_immediateVBO);
	m_deviceContext->IASetInputLayout(m_currentShader->m_inputLayout);
	m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	m_deviceContext->VSSetShader(m_currentShader->m_vertexShader, nullptr, 0);
	m_deviceContext->PSSetShader(m_currentShader->m_pixelShader, nullptr, 0);
	
	//TODO VERIFY
	if ((int)m_desiredSamplerMode < 0 && (int)m_desiredSamplerMode >(int)SamplerMode::COUNT)
	{
		m_samplerState = m_samplerStates[(int)m_desiredSamplerMode];
	}
	m_deviceContext->PSSetSamplers(0, 1, &m_samplerState);
	DrawVertexBuffer(m_immediateVBO, numVertexes);
}

//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData)
{
	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData, Stringf("CreateTextureFromData failed for \"%s\" - texelData was null!", name));
	GUARANTEE_OR_DIE(bytesPerTexel >= 3 && bytesPerTexel <= 4, Stringf("CreateTextureFromData failed for \"%s\" - unsupported BPP=%i (must be 3 or 4)", name, bytesPerTexel));
	GUARANTEE_OR_DIE(dimensions.x > 0 && dimensions.y > 0, Stringf("CreateTextureFromData failed for \"%s\" - illegal texture dimensions (%i x %i)", name, dimensions.x, dimensions.y));

	Texture* newTexture = new Texture(dimensions, name);

	m_loadedTextures.push_back(newTexture);
	return newTexture;
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindTexture(Texture* texture)
{
	//if (texture)
	//{
	//	//	glEnable(GL_TEXTURE_2D);
	//	//	glBindTexture(GL_TEXTURE_2D, texture->m_textureID);
	//}
	//else
	//{
	////	glDisable(GL_TEXTURE_2D);
	//}
	if (texture)
	{
		m_deviceContext->PSSetShaderResources(0, 1, &texture->m_shaderResourceView);
	}
	else
	{
		m_deviceContext->PSSetShaderResources(0, 1, &m_defaultTexture->m_shaderResourceView);
	}
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::GetTextureFromFileName(char const* fileDataPath)
{
	for (Texture* texture : m_loadedTextures)
	{
		if (texture && texture->GetImageFilePath() == fileDataPath)
		{
			return texture;
		}
	}
	return nullptr;
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromImage(const Image& image)
{
	Texture* newTexture = new Texture(image.GetDimensions(), image.GetImageFilePath());
	m_loadedTextures.push_back(newTexture);

	D3D11_TEXTURE2D_DESC textureDesc = {};
	textureDesc.Width = image.GetDimensions().x;
	textureDesc.Height = image.GetDimensions().y;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.Usage = D3D11_USAGE_IMMUTABLE;
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	D3D11_SUBRESOURCE_DATA textureData;
	textureData.pSysMem = image.GetRawData();
	textureData.SysMemPitch = 4 * image.GetDimensions().x;

	HRESULT hr = m_device->CreateTexture2D(&textureDesc, &textureData, &newTexture->m_texture);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE(Stringf("CreateTextureFromImage failed for image file \"%s\".", image.GetImageFilePath()));
	}

	hr = m_device->CreateShaderResourceView(newTexture->m_texture, NULL, &newTexture->m_shaderResourceView);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE(Stringf("CreateShaderResourceView failed for image file \"%s\".", image.GetImageFilePath()));
	}

	return newTexture;
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindShader(Shader* shader)
{
	if (shader == nullptr)
	{
		shader = m_defaultShader;
	}
	if (shader == nullptr)
	{
		ERROR_AND_DIE("No shader available to bind + default shader is missing");
	}

	m_currentShader = shader;

	m_deviceContext->VSSetShader(shader->m_vertexShader, nullptr, 0);
	m_deviceContext->PSSetShader(shader->m_pixelShader, nullptr, 0);
	m_deviceContext->IASetInputLayout(shader->m_inputLayout);
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::CreateOrGetTextureFromFile(char const* imageFilePath)
{
	Texture* existingTexture = GetTextureFromFileName(imageFilePath);
	if (existingTexture != nullptr)
	{
		return existingTexture;
	}

	Texture* newTexture = CreateTextureFromFile(imageFilePath);
	return newTexture;
}

//-----------------------------------------------------------------------------------------------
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

//------------------------------------------------------------------------------------------------
VertexBuffer* Renderer::CreateVertexBuffer(const unsigned int size, unsigned int stride)
{
	VertexBuffer* vbo = new VertexBuffer(m_device, size, stride);
	return vbo;
}

//------------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo)
{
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
}

//------------------------------------------------------------------------------------------------
void Renderer::BindVertexBuffer(VertexBuffer* vbo)
{
	UINT stride = vbo->m_stride;
	UINT offset = 0;
	ID3D11Buffer* buffer = vbo->m_buffer;
	m_deviceContext->IASetVertexBuffers(0, 1, &buffer, &stride, &offset);
}

//------------------------------------------------------------------------------------------------
void Renderer::DrawVertexBuffer(VertexBuffer* vbo, unsigned int vertexCount)
{
	SetStatesIfChanged();
	BindVertexBuffer(vbo);
	m_deviceContext->Draw(vertexCount, 0);
}

//------------------------------------------------------------------------------------------------
ConstantBuffer* Renderer::CreateConstantBuffer(const unsigned int size)
{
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
	m_deviceContext->VSSetConstantBuffers(slot, 1, &cbo->m_buffer);
	m_deviceContext->PSSetConstantBuffers(slot, 1, &cbo->m_buffer);
}

//------------------------------------------------------------------------------------------------
void Renderer::SetStatesIfChanged()
{
	float blendFactor[4] = { 0.f, 0.f, 0.f, 0.f};
	UINT sampleMask = 0xffffffff;

	ID3D11BlendState* desiredBlend = nullptr;
	if ((int)m_desiredBlendMode >= 0 && (int)m_desiredBlendMode < (int)BlendMode::BLEND_STATES)
	{
		desiredBlend = m_blendStates[(int)m_desiredBlendMode];
	}
	m_deviceContext->OMSetBlendState(m_blendState, blendFactor, sampleMask);
}

//------------------------------------------------------------------------------------------------
void Renderer::SetSamplerMode(SamplerMode samplerMode)
{
	m_desiredSamplerMode = samplerMode;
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
Texture* Renderer::CreateTextureFromFile(char const* imageFilePath)
{
	Image image(imageFilePath);
	Texture* newTexture = CreateTextureFromImage(image);
	return newTexture;
}

//------------------------------------------------------------------------------------------------
void Renderer::SetBlendMode(BlendMode blendMode)
{
	//if (blendMode == BlendMode::ALPHA) // enum class BlendMode, defined near top of Renderer.hpp
	//{
	//	//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//	
	//}
	//else if (blendMode == BlendMode::ADDITIVE)
	//{
	////	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	//}
	//else
	//{
	//	ERROR_AND_DIE(Stringf("Unknown / unsupported blend mode #%i", blendMode));
	//}
	m_desiredBlendMode = blendMode;
}

//------------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader(char const* shaderName, char const* shaderSource)
{
	if (!m_device)
	{
		ERROR_AND_DIE("CreateShader called before device exists");
	}
	
	// Create a new shader config and create a new shader with it.
	ShaderConfig config;
	config.m_name = shaderName;
	Shader* shader = new Shader(config);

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

	// Create an input layout and store it on the new shader we created.
	D3D11_INPUT_ELEMENT_DESC inputElementDisc[] = 
	{
		{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,
			0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM,
			0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,
			0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
	};
	UINT numElements = ARRAYSIZE(inputElementDisc);
	hr = m_device->CreateInputLayout(inputElementDisc, numElements, vsByteCode.data(), vsByteCode.size(), &shader->m_inputLayout);
	if (!SUCCEEDED(hr))
	{
		delete shader;
		ERROR_AND_DIE("Failed to create input layout");
	}

	// Add the newly created shader to our cache and return it.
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
			errorBlob->Release();
		}
		return false;
	}

	outByteCode.resize(shaderBlob->GetBufferSize());
	memcpy(outByteCode.data(), shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize());
	shaderBlob->Release();
	return true;
}