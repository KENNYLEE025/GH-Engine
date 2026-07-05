#define WIN32_LEAN_AND_MEAN
#include <WinSock2.h>
#include <WS2TCPIP.h>
#include <Windows.h>
#pragma comment(lib, "Ws2_32.lib")

#include "Engine/NetworkSystem/NetworkSystem.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

typedef uint32_t u32;
typedef uint16_t u16;
typedef fd_set FileDescriptor;

//--------------------------------------------------------------------------------------------------------------------------------------------------
NetworkSystem::NetworkSystem(NetworkSystemConfig const& config)
	: m_config(config)
{

}

//--------------------------------------------------------------------------------------------------------------------------------------------------
NetworkSystem::~NetworkSystem()
{

}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::Startup()
{
	WSADATA data;
	
	int errorCode = WSAStartup(MAKEWORD(2, 2), &data);
	GUARANTEE_OR_DIE(errorCode == 0, Stringf("WSAStartup failed with error %d", errorCode));

	// Hardcoded defaults:
	std::string defaultRemoteAddress = "127.0.0.0";
	unsigned short defaultPortNumber = 3101;
	if (m_config.m_canStartClient)	StartClient(defaultRemoteAddress, defaultPortNumber);
	if (m_config.m_canStartServer)	StartServer(defaultPortNumber);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::Shutdown()
{
	StopClient();
	StopServer();
	WSACleanup();
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StartServer(unsigned short portNumber)
{
	// Create a server listen socket
	SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (serverSocket == INVALID_SOCKET)
	{
		g_engine->m_console->AddLine(Stringf("[Network] Invalid server socket: Failed with error: %ld", WSAGetLastError()), DevConsole::COLOR_ERROR);
		return;
	}
	
	// Set listen socket to non-blocking
	unsigned long blockingMode = 1;
	int result = ioctlsocket(serverSocket, FIONBIO, &blockingMode);
	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network-Server] Could not set listener socket to non-blocking. Error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		closesocket(serverSocket);
		return;
	}
	
	// Bind the server listen socket to an incoming port:
	u32 ipAddressU32 = INADDR_ANY;
	u16 listeningPortU16 = portNumber;
	
	sockaddr_in socketInAddress{};
	socketInAddress.sin_family = AF_INET;
	socketInAddress.sin_addr.S_un.S_addr = htonl(ipAddressU32);
	socketInAddress.sin_port = htons(listeningPortU16);
	
	result = bind(serverSocket, (sockaddr*)&socketInAddress, (int)sizeof(socketInAddress));
	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network] Server failed to bind. Error code %ld", WSAGetLastError()), DevConsole::COLOR_ERROR);
		closesocket(serverSocket);
		return;
	}
	
	result = listen(serverSocket, SOMAXCONN);
	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network] Server failed to listen. Error code %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		closesocket(serverSocket);
		return;
	}

	m_serverState = NET_STATE_SERVER_LISTENING;
	m_serverListenerSocket = (uintptr_t)(serverSocket);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StartClient(std::string remoteAddress, unsigned short portNumber)
{
	SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (clientSocket == INVALID_SOCKET)
	{
		g_engine->m_console->AddLine(Stringf("Invalid client socket: Failed with error: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		return;
	}

	// Set client socket to non-blocking
	unsigned long blockingMode = 1;
	int result = ioctlsocket(clientSocket, FIONBIO, &blockingMode);
	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network-Client] Could not set client socket to non-blocking. Failed with error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		closesocket(clientSocket);
		return;
	}

	// Begin connecting to a server
	IN_ADDR inAddress;
	// result = inet_pton(AF_INET, "127.0.0.1", &inAddress);
	result = inet_pton(AF_INET, (PCSTR)remoteAddress.c_str(), &inAddress);
	if (result != 1)
	{
		g_engine->m_console->AddLine(Stringf("[Network-Client] Could not connect to IP:  127.0.0.1. Failed with error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		closesocket(clientSocket);
		return;
	}

	u32 serverIPAddressU32 = ntohl(inAddress.S_un.S_addr);
	u16 serverPortU16 = portNumber;
	sockaddr_in socketInAddress = {};
	socketInAddress.sin_family = AF_INET;
	socketInAddress.sin_addr.S_un.S_addr = htonl(serverIPAddressU32);
	socketInAddress.sin_port = htons(serverPortU16);

	result = connect(clientSocket, (sockaddr*)(&socketInAddress), (int)sizeof(socketInAddress));
	if (result == SOCKET_ERROR)
	{
		int socketErrorCode = WSAGetLastError();
		if (socketErrorCode != WSAEWOULDBLOCK)
		{
			g_engine->m_console->AddLine(Stringf("[Network-Client] Could not connect to the server. Failed with error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
			closesocket(clientSocket);
			return;
		}

		g_engine->m_console->AddLine("[Network-Client] Connection in progress", DevConsole::COLOR_INFO_MINOR);

		m_clientSocket = clientSocket;
		m_clientState = NET_STATE_CLIENT_CONNECTING;
		return;
	}

	g_engine->m_console->AddLine("[Network-Client] Connected to server", DevConsole::COLOR_INFO_MAJOR);
	m_clientSocket = clientSocket;
	m_clientState = NET_STATE_CLIENT_CONNECTED;
	
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StopServer()
{
	if (m_serverClientSocket != 0)
	{
		closesocket((SOCKET)m_serverClientSocket);
		m_serverClientSocket = 0;
	}

	if (m_serverListenerSocket != 0)
	{
		closesocket((SOCKET)m_serverListenerSocket);
		m_serverListenerSocket = 0;
	}

	m_serverState = NET_STATE_INACTIVE;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StopClient()
{
	if (m_clientSocket != 0)
	{
		closesocket((SOCKET)m_clientSocket);
		m_clientSocket = 0;
	}

	m_clientState = NET_STATE_INACTIVE;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame()
{
	BeginFrame_Server();
	BeginFrame_Client();
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::EndFrame()
{

}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Server()
{
	if (m_serverState != NET_STATE_SERVER_LISTENING)	return;
	if (m_serverClientSocket != 0)	return;
	BeginFrame_Server_Listening();
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Server_Listening()
{
	SOCKET serverListenerSocket = (SOCKET)m_serverListenerSocket;
	SOCKET newClientSocket = accept(serverListenerSocket, NULL, NULL);
	if (newClientSocket == INVALID_SOCKET)
	{
		int errorCode = WSAGetLastError();
		if (errorCode == WSAEWOULDBLOCK)	return;

		g_engine->m_console->AddLine(Stringf("[Network-Server] accept() failed. Error code: %d", errorCode), DevConsole::COLOR_ERROR);
		return;
	}

	unsigned long blockingMode = 1;
	int result = ioctlsocket(newClientSocket, FIONBIO, &blockingMode);
	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network-Server] Failed to set client socket non-blocking. Error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		closesocket(newClientSocket);
		return;
	}

	m_serverClientSocket = (uintptr_t)newClientSocket;
	g_engine->m_console->AddLine("[Network-Server] Client connected.", DevConsole::COLOR_INFO_MAJOR);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::EndFrame_Server()
{

}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Client()
{
	if (m_clientState == NET_STATE_CLIENT_CONNECTING)
	{
		BeginFrame_Client_Connecting();
	}
	else if (m_clientState == NET_STATE_CLIENT_CONNECTED)
	{
		BeginFrame_Client_Connected();
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::EndFrame_Client()
{

}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Client_Connecting()
{
	FileDescriptor writeSockets;
	FileDescriptor errorSockets;

	FD_ZERO(&writeSockets);
	FD_ZERO(&errorSockets);

	FD_SET(m_clientSocket, &writeSockets);
	FD_SET(m_clientSocket, &errorSockets);

	timeval waitTime = {};
	int result = select(0, NULL, &writeSockets, &errorSockets, &waitTime);

	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network-Client] select failed. Error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		StopClient();
		return;
	}
	if (result == 0)
	{
		return;		// Continue connecting
	}

	// Connection test
	if (FD_ISSET(m_clientSocket, &errorSockets))
	{
		g_engine->m_console->AddLine("[Network-Client] Connection failed", DevConsole::COLOR_ERROR);
		StopClient();
		return;
	}

	if (FD_ISSET(m_clientSocket, &writeSockets))
	{
		int socketError = 0;
		int socketErrorSize = sizeof(socketError);
		result = getsockopt(m_clientSocket, SOL_SOCKET, SO_ERROR, (char*)&socketError, &socketErrorSize);

		if (result == SOCKET_ERROR || socketError != 0)
		{
			g_engine->m_console->AddLine(Stringf("[Network-Client] Connection failed. SO_ERROR: %d", socketError), DevConsole::COLOR_ERROR);
			StopClient();
			return;
		}

		g_engine->m_console->AddLine("[Network-Client] Connected to server.", DevConsole::COLOR_INFO_MAJOR);
		m_clientState = NET_STATE_CLIENT_CONNECTED;
		return;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Client_Connected()
{
	SOCKET clientSocket = (SOCKET)m_clientSocket;

	if (!m_sendingBuffer.empty())
	{
		// Client Connected - Send
		int result = send(clientSocket, m_sendingBuffer.data(), (int)m_sendingBuffer.size(), 0);
		if (result > 0)
		{
			m_sendingBuffer.erase(0, result);
		}
		else if (result == SOCKET_ERROR)
		{
			int socketErrorCode = WSAGetLastError();
			if (socketErrorCode != WSAEWOULDBLOCK)
			{
				g_engine->m_console->AddLine(Stringf("[Network-Client] send() failed. SO_ERROR: %d", socketErrorCode), DevConsole::COLOR_ERROR);
				StopClient();
				return;
			}
		}
	}

	// Client Connected - Receive
	char receivingBuffer[512] = {};
	int result = recv(clientSocket, receivingBuffer, 512, 0);
	
	if (result > 0)
	{
		m_receivingBuffer.append(receivingBuffer, result);
	}
	else if (result == 0)
	{
		g_engine->m_console->AddLine("[Network-Client] Server Disconnected", DevConsole::COLOR_INFO_MINOR);
		StopClient();
		return;
	}
	else
	{
		int socketErrorCode = WSAGetLastError();
		if (socketErrorCode != WSAEWOULDBLOCK)
		{
			g_engine->m_console->AddLine(Stringf("[Network-Client] recv() failed. SO_ERROR: %d", socketErrorCode), DevConsole::COLOR_ERROR);
			StopClient();
			return;
		}
	}
}