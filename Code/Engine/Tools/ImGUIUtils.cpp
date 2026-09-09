#include "Engine/Tools/ImGuiUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include "ThirdParty/ImGui/imgui.h"
#include "ThirdParty/ImGui/imgui_impl_win32.h"
#include "ThirdParty/ImGui/imgui_impl_dx11.h"

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::Startup(void* windowHandle, Renderer* renderer)
{
	if (m_hasStarted)	return;
	if (windowHandle == nullptr || renderer == nullptr)	return;
	m_renderer = renderer;

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	// Config 
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	io.IniFilename = nullptr;

	ImGui::StyleColorsDark();

	HWND hwnd = static_cast<HWND>(windowHandle);

	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(m_renderer->GetDevice(), m_renderer->GetDeviceContext());

	m_hasStarted = true;
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::Shutdown()
{
	if (!m_hasStarted)		return;

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyPlatformWindows();
	ImGui::DestroyContext();
	m_renderer = nullptr;
	m_hasStarted = false;
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::BeginFrame()
{
	if (!m_isEnabled || !m_hasStarted)	return;

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::RenderDemoWindow()
{
	if (!m_isEnabled || !m_hasStarted)	return;

	if (m_showDemoWindow)
	{
		ImGui::ShowDemoWindow(&m_showDemoWindow);
	}
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::EndFrame()
{
	if (!m_isEnabled || !m_hasStarted)	return;

	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

//-----------------------------------------------------------------------------------------------
bool ImGuiUtils::IsEnabled() const
{
	return m_isEnabled;
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::SetIsEnabled(bool isEnabled)
{
	m_isEnabled = isEnabled;
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::ToggleEnabled()
{
	m_isEnabled = !m_isEnabled;
}

//-----------------------------------------------------------------------------------------------
bool ImGuiUtils::WantsKeyboard() const
{
	if (!m_isEnabled || !m_hasStarted)	return false;

	return ImGui::GetIO().WantCaptureKeyboard;
}

//-----------------------------------------------------------------------------------------------
bool ImGuiUtils::WantsMouse() const
{
	if (!m_isEnabled || !m_hasStarted)	return false;

	return ImGui::GetIO().WantCaptureMouse;
}

//-----------------------------------------------------------------------------------------------
bool ImGuiUtils::IsDemoWindowEnabled() const
{
	return m_showDemoWindow;
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::SetDemoWindowEnabled(bool isEnabled)
{
	m_showDemoWindow = isEnabled;
}

//-----------------------------------------------------------------------------------------------
void ImGuiUtils::ToggleDemoWindow()
{
	m_showDemoWindow = !m_showDemoWindow;
}