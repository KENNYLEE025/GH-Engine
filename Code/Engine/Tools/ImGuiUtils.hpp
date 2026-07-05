#pragma once

class Renderer;

//--------------------------------------------------------------------------------------------------------------------------------------------------
struct ImGuiConfig
{
	bool m_isEnabled = false;
};

//--------------------------------------------------------------------------------------------------------------------------------------------------
class ImGuiUtils
{
public:
	ImGuiUtils() = default;
	~ImGuiUtils() = default;

	void Startup(void* windowHandle, Renderer* renderer);
	void Shutdown();

	void BeginFrame();
	void EndFrame();

	void RenderDemoWindow();

	bool IsEnabled() const;
	void SetIsEnabled(bool isEnabled);
	void ToggleEnabled();

	bool IsDemoWindowEnabled() const;
	void SetDemoWindowEnabled(bool isEnabled);
	void ToggleDemoWindow();

	bool WantsKeyboard() const;
	bool WantsMouse() const;

private:
	Renderer* m_renderer = nullptr;

	bool m_isEnabled = true;
	bool m_showDemoWindow = true;
	bool m_hasStarted = false;
};