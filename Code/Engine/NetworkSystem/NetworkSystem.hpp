#pragma once

#include <string>

//--------------------------------------------------------------------------------------------------------------------------------------------------
enum NetworkState
{
	NET_STATE_INACTIVE,				// No network engagement
	NET_STATE_IDLE,					// Network is active but not connecting or listening
	NET_STATE_SERVER_LISTENING,		// Server listening
	NET_STATE_CLIENT_CONNECTING,	// Client connecting
	NET_STATE_CLIENT_CONNECTED		// Client connected
};

//--------------------------------------------------------------------------------------------------------------------------------------------------
struct NetworkSystemConfig
{
	bool m_isEnabled = false;		// 
	bool m_canStartServer = false;	// 
	bool m_canStartClient = false;	// 
};

//--------------------------------------------------------------------------------------------------------------------------------------------------
class NetworkSystem
{
public:
	NetworkSystem(NetworkSystemConfig const& config);
	~NetworkSystem();

	void Startup();
	void Shutdown();

	void BeginFrame();
	void EndFrame();

	void StartServer(unsigned short portNumber);
	void StartClient(std::string remoteAddress, unsigned short portNumber);

	void StopServer();
	void StopClient();

private:
	void BeginFrame_Server();
	void BeginFrame_Server_Listening();
	void EndFrame_Server();

	void BeginFrame_Client();
	void BeginFrame_Client_Connecting();
	void BeginFrame_Client_Connected();

	void EndFrame_Client();

private:
	NetworkSystemConfig		m_config;

	NetworkState			m_serverState = NET_STATE_INACTIVE;
	uintptr_t				m_serverListenerSocket = 0;
	uintptr_t				m_serverClientSocket = 0;
	
	NetworkState			m_clientState = NET_STATE_INACTIVE;
	uintptr_t				m_clientSocket = 0;

	std::string				m_receivingBuffer;
	std::string				m_sendingBuffer;
};