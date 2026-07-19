#pragma once

#include <cstdint>
#include <deque>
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

	// std::string m_remoteAddress = "127.0.0.1";
	// unsigned short m_portNumber = 3100;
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

	NetworkState GetNetworkState() const;

	// Remote Command Functions
	void SendRemoteCommand(std::string const& commandText);
	void SendRemoteCommand_Console(std::string const& consoleLine);
	void ExecuteReceivedRemoteCommand(std::string const& commandText, char const* debugName);
	void ProcessReceivedCommandBuffer(char const* debugName);

	void RequestDisconnectAfterSend();
	bool HasPendingSendData() const;

private:
	void BeginFrame_Server_Listening();

	void BeginFrame_Client_Connecting();
	void BeginFrame_Client_Connected();
	
	bool CanReceiveFromSocket(uintptr_t socketHandle, char const* debugName);
	bool CanFlushSendQueueToSocket(uintptr_t socketHandle, char const* debugName);

	void PrintErrorDescriptionFromCode(int errorCode);

	void QueueRemoteCommand(std::string const& commandText);
	
private:
	NetworkSystemConfig			m_config;

	NetworkState				m_networkState = NET_STATE_INACTIVE;
	uintptr_t					m_serverListenerSocket = 0;
	uintptr_t					m_serverClientSocket = 0;

	uintptr_t					m_clientSocket = 0;

	std::deque<char>			m_receivingBuffer;
	std::deque<char>			m_sendingBuffer;

	bool m_shouldDisconnectAfterSend = false;
};