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
	if (errorCode != 0)
	{
		g_engine->m_console->AddLine(Stringf("WSAStartup failed with error %d", errorCode), DevConsole::COLOR_ERROR);
		PrintErrorDescriptionFromCode(errorCode);
		m_networkState = NET_STATE_INACTIVE;
		return;
	}

	m_networkState = NET_STATE_IDLE;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::Shutdown()
{
	if (m_networkState == NET_STATE_SERVER_LISTENING)
	{
		StopServer();
	}
	else if (m_networkState == NET_STATE_CLIENT_CONNECTING || m_networkState == NET_STATE_CLIENT_CONNECTED)
	{
		StopClient();
	}

	WSACleanup();
	m_networkState = NET_STATE_INACTIVE;

	m_receivingBuffer.clear();
	m_sendingBuffer.clear();
	m_shouldDisconnectAfterSend = false;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StartServer(unsigned short portNumber)
{
	if (m_networkState == NET_STATE_INACTIVE)
	{
		g_engine->m_console->AddLine("[Network-Server] Cannot start server before Startup()", DevConsole::COLOR_ERROR);
		return;
	}

	if (m_networkState != NET_STATE_IDLE)
	{
		g_engine->m_console->AddLine("[Network-Server] Cannot start because NetworkSystem is already active", DevConsole::COLOR_ERROR);
		return;
	}

	// Create a server listen socket
	SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (serverSocket == INVALID_SOCKET)
	{
		// CheckErrorStatus()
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
		PrintErrorDescriptionFromCode(WSAGetLastError());
		closesocket(serverSocket);
		return;
	}
	
	result = listen(serverSocket, SOMAXCONN);
	if (result == SOCKET_ERROR)
	{
		g_engine->m_console->AddLine(Stringf("[Network] Server failed to listen. Error code %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
		PrintErrorDescriptionFromCode(WSAGetLastError());
		closesocket(serverSocket);
		return;
	}

	m_networkState = NET_STATE_SERVER_LISTENING;
	m_serverListenerSocket = (uintptr_t)serverSocket;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StartClient(std::string remoteAddress, unsigned short portNumber)
{
	if (m_networkState == NET_STATE_INACTIVE)
	{
		g_engine->m_console->AddLine("[Network-Client] Cannot start client before Startup().", DevConsole::COLOR_ERROR);
		return;
	}

	if (m_networkState != NET_STATE_IDLE)
	{
		g_engine->m_console->AddLine("[Network-Client] Cannot start client because NetworkSystem is already active.", DevConsole::COLOR_ERROR);
		return;
	}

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
			PrintErrorDescriptionFromCode(socketErrorCode);
			closesocket(clientSocket);
			return;
		}

		g_engine->m_console->AddLine("[Network-Client] Connection in progress", DevConsole::COLOR_INFO_MINOR);

		m_clientSocket = clientSocket;
		m_networkState = NET_STATE_CLIENT_CONNECTING;
		return;
	}

	g_engine->m_console->AddLine("[Network-Client] Connected to server", DevConsole::COLOR_INFO_MAJOR);
	m_clientSocket = clientSocket;
	m_networkState = NET_STATE_CLIENT_CONNECTED;
	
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

	m_receivingBuffer.clear();
	m_sendingBuffer.clear();
	m_shouldDisconnectAfterSend = false;

	if (m_networkState != NET_STATE_INACTIVE)
	{
		m_networkState = NET_STATE_IDLE;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::StopClient()
{
	if (m_clientSocket != 0)
	{
		closesocket((SOCKET)m_clientSocket);
		m_clientSocket = 0;
	}

	m_receivingBuffer.clear();
	m_sendingBuffer.clear();
	m_shouldDisconnectAfterSend = false;

	if (m_networkState != NET_STATE_INACTIVE)
	{
		m_networkState = NET_STATE_IDLE;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
NetworkState NetworkSystem::GetNetworkState() const
{
	return m_networkState;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame()
{
	switch (m_networkState)
	{
		case NET_STATE_INACTIVE:
		case NET_STATE_IDLE:
			return;

		case NET_STATE_SERVER_LISTENING:
			BeginFrame_Server_Listening();
			return;

		case NET_STATE_CLIENT_CONNECTING:
			BeginFrame_Client_Connecting();
			return;

		case NET_STATE_CLIENT_CONNECTED:
			BeginFrame_Client_Connected();
			return;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::EndFrame()
{
	
}


//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Server_Listening()
{
	// If we do not have a client yet, try to accept one.
	if (m_serverClientSocket == 0)
	{
		SOCKET serverListenerSocket = (SOCKET)m_serverListenerSocket;
		SOCKET newClientSocket = accept(serverListenerSocket, nullptr, nullptr);

		if (newClientSocket == INVALID_SOCKET)
		{
			int errorCode = WSAGetLastError();

			if (errorCode != WSAEWOULDBLOCK)
			{
				g_engine->m_console->AddLine(Stringf("[Network-Server] accept() failed. Error code: %d", errorCode), DevConsole::COLOR_ERROR);
				PrintErrorDescriptionFromCode(errorCode);
			}
		}
		else
		{
			unsigned long blockingMode = 1;
			int result = ioctlsocket(newClientSocket, FIONBIO, &blockingMode);

			if (result == SOCKET_ERROR)
			{
				g_engine->m_console->AddLine(Stringf("[Network-Server] Failed to set client socket non-blocking. Error code: %d", WSAGetLastError()), DevConsole::COLOR_ERROR);
				closesocket(newClientSocket);
			}
			else
			{
				m_serverClientSocket = (uintptr_t)newClientSocket;
				g_engine->m_console->AddLine("[Network-Server] Client connected.", DevConsole::COLOR_INFO_MAJOR);
			}
		}
	}

	if (m_serverClientSocket == 0)	return;

	// If we have a connected client, update it.
	if (!CanReceiveFromSocket(m_serverClientSocket, "Network-Server"))
	{
		closesocket((SOCKET)m_serverClientSocket);
		m_serverClientSocket = 0;
		m_receivingBuffer.clear();
		m_sendingBuffer.clear();
		m_shouldDisconnectAfterSend = false;
		return;
	}

	if (m_serverClientSocket == 0)	return;

	if (!CanFlushSendQueueToSocket(m_serverClientSocket, "Network-Server"))
	{
		closesocket((SOCKET)m_serverClientSocket);
		m_serverClientSocket = 0;
		m_receivingBuffer.clear();
		m_sendingBuffer.clear();
		m_shouldDisconnectAfterSend = false;
		return;
	}

	if (m_shouldDisconnectAfterSend && !HasPendingSendData())
	{
		m_shouldDisconnectAfterSend = false;

		closesocket((SOCKET)m_serverClientSocket);
		m_serverClientSocket = 0;

		m_receivingBuffer.clear();
		m_sendingBuffer.clear();

		g_engine->m_console->AddLine("[Network-Server] Disconnect command sent; remote client connection closed.", DevConsole::COLOR_INFO_MINOR);
		return;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Client_Connecting()
{
	SOCKET clientSocket = (SOCKET)m_clientSocket;

	FileDescriptor writeSockets;
	FileDescriptor errorSockets;

	FD_ZERO(&writeSockets);
	FD_ZERO(&errorSockets);

	FD_SET(clientSocket, &writeSockets);
	FD_SET(clientSocket, &errorSockets);

	timeval waitTime = {};
	int result = select(0, nullptr, &writeSockets, &errorSockets, &waitTime);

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
	if (FD_ISSET(clientSocket, &errorSockets))
	{
		g_engine->m_console->AddLine("[Network-Client] Connection failed", DevConsole::COLOR_ERROR);
		StopClient();
		return;
	}

	if (FD_ISSET(clientSocket, &writeSockets))
	{
		int socketError = 0;
		int socketErrorSize = sizeof(socketError);
		result = getsockopt(clientSocket, SOL_SOCKET, SO_ERROR, (char*)&socketError, &socketErrorSize);

		if (result == SOCKET_ERROR || socketError != 0)
		{
			g_engine->m_console->AddLine(Stringf("[Network-Client] Connection failed. SO_ERROR: %d", socketError), DevConsole::COLOR_ERROR);
			StopClient();
			return;
		}

		g_engine->m_console->AddLine("[Network-Client] Connected to server.", DevConsole::COLOR_INFO_MAJOR);
		m_networkState = NET_STATE_CLIENT_CONNECTED;
		return;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame_Client_Connected()
{
	SOCKET clientSocket = (SOCKET)m_clientSocket;

	if (!CanReceiveFromSocket(clientSocket, "Network-Client"))
	{
		StopClient();
		return;
	}

	if (m_networkState != NET_STATE_CLIENT_CONNECTED || m_clientSocket == 0)
	{
		return;
	}
	if (!CanFlushSendQueueToSocket(clientSocket, "Network-Client"))
	{
		StopClient();
		return;
	}

	if (m_shouldDisconnectAfterSend && !HasPendingSendData())
	{
		m_shouldDisconnectAfterSend = false;
		StopClient();
		return;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
bool NetworkSystem::CanReceiveFromSocket(uintptr_t socketHandle, char const* debugName)
{
	if (socketHandle == 0)	return true;

	SOCKET socket = (SOCKET)socketHandle;

	char receiveBuffer[1200] = {};
	int result = recv(socket, receiveBuffer, sizeof(receiveBuffer), 0);

	if (result > 0)
	{
		for (int byteIndex = 0; byteIndex < result; ++byteIndex)
		{
			m_receivingBuffer.push_back(receiveBuffer[byteIndex]);
		}

		DebuggerPrintf(Stringf("[%s] Received %d bytes.\n", debugName, result).c_str());

		ProcessReceivedCommandBuffer(debugName);

		return true;
	}

	if (result == 0)
	{
		g_engine->m_console->AddLine(Stringf("[%s] Remote disconnected.", debugName), DevConsole::COLOR_INFO_MAJOR);

		return false;
	}

	int errorCode = WSAGetLastError();
	if (errorCode == WSAEWOULDBLOCK)
	{
		return true;
	}

	g_engine->m_console->AddLine(Stringf("[%s] recv() failed. Error code: %d", debugName, errorCode), DevConsole::COLOR_ERROR);
	PrintErrorDescriptionFromCode(errorCode);

	return false;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
bool NetworkSystem::CanFlushSendQueueToSocket(uintptr_t socketHandle, char const* debugName)
{
	if (socketHandle == 0)			return true;
	if (m_sendingBuffer.empty())	return true;

	SOCKET socket = (SOCKET)socketHandle;
	char sendBuffer[1200] = {};
	int numBytesToSend = 0;

	while (!m_sendingBuffer.empty() && numBytesToSend < (int)sizeof(sendBuffer))
	{
		sendBuffer[numBytesToSend] = m_sendingBuffer.front();
		m_sendingBuffer.pop_front();
		numBytesToSend++;
	}

	int result = send(socket, sendBuffer, numBytesToSend, 0);

	if (result > 0)
	{
		if (result < numBytesToSend)
		{
			for (int byteIndex = numBytesToSend - 1; byteIndex >= result; --byteIndex)
			{
				m_sendingBuffer.push_front(sendBuffer[byteIndex]);
			}
		}

		return true;
	}
	
	if (result == SOCKET_ERROR)
	{
		int errorCode = WSAGetLastError();

		for (int byteIndex = numBytesToSend - 1; byteIndex >= 0; --byteIndex)
		{
			m_sendingBuffer.push_front(sendBuffer[byteIndex]);
		}

		if (errorCode == WSAEWOULDBLOCK)
		{
			return true;
		}
		g_engine->m_console->AddLine(Stringf("[%s] send() failed. Error code: %d", debugName, errorCode), DevConsole::COLOR_ERROR);
		PrintErrorDescriptionFromCode(errorCode);
		return false;
	}

	return true;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::PrintErrorDescriptionFromCode(int errorCode)
{
	// ---------------------------------------------------------------------------------------------------------------------------------------------
	// Based on network error code: https://learn.microsoft.com/en-us/windows/win32/winsock/windows-sockets-error-codes-2
	switch (errorCode)
	{
		case WSA_INVALID_HANDLE:		g_engine->m_console->AddLine("WSA_INVALID_HANDLE: Specified event object handle is invalid.", DevConsole::COLOR_ERROR);			break;
		case WSA_NOT_ENOUGH_MEMORY:		g_engine->m_console->AddLine("WSA_NOT_ENOUGH_MEMORY: Insufficient memory available.", DevConsole::COLOR_ERROR);					break;
		case WSA_INVALID_PARAMETER:		g_engine->m_console->AddLine("WSA_INVALID_PARAMETER: One or more parameters are invalid.", DevConsole::COLOR_ERROR);			break;
		case WSA_OPERATION_ABORTED:		g_engine->m_console->AddLine("WSA_OPERATION_ABORTED: Overlapped operation aborted.", DevConsole::COLOR_ERROR);					break;
		case WSA_IO_INCOMPLETE:			g_engine->m_console->AddLine("WSA_IO_INCOMPLETE: Overlapped I/O event object not in signaled state.", DevConsole::COLOR_ERROR);	break;
		case WSA_IO_PENDING:			g_engine->m_console->AddLine("WSA_IO_PENDING: Overlapped operations will complete later.", DevConsole::COLOR_ERROR);			break;

		case WSAEINTR:					g_engine->m_console->AddLine("WSAEINTR: Interrupted function call.", DevConsole::COLOR_ERROR);									break;
		case WSAEBADF:					g_engine->m_console->AddLine("WSAEBADF: File handle is not valid.", DevConsole::COLOR_ERROR);									break;
		case WSAEACCES:					g_engine->m_console->AddLine("WSAEACCES: Permission denied.", DevConsole::COLOR_ERROR);											break;
		case WSAEFAULT:					g_engine->m_console->AddLine("WSAEFAULT: Bad address.", DevConsole::COLOR_ERROR);												break;
		case WSAEINVAL:					g_engine->m_console->AddLine("WSAEINVAL: Invalid argument.", DevConsole::COLOR_ERROR);											break;
		case WSAEMFILE:					g_engine->m_console->AddLine("WSAEMFILE: Too many open files.", DevConsole::COLOR_ERROR);										break;
		case WSAEWOULDBLOCK:			g_engine->m_console->AddLine("WSAEWOULDBLOCK: Resource temporarily unavailable.", DevConsole::COLOR_ERROR);						break;
		case WSAEINPROGRESS:			g_engine->m_console->AddLine("WSAEINPROGRESS: Operation now in progress.", DevConsole::COLOR_ERROR);							break;
		case WSAEALREADY:				g_engine->m_console->AddLine("WSAEALREADY: Operation already in progress.", DevConsole::COLOR_ERROR);							break;
		case WSAENOTSOCK:				g_engine->m_console->AddLine("WSAENOTSOCK: Socket operation on nonsocket.", DevConsole::COLOR_ERROR);							break;
		case WSAEDESTADDRREQ:			g_engine->m_console->AddLine("WSAEDESTADDRREQ: Destination address required.", DevConsole::COLOR_ERROR);						break;
		case WSAEMSGSIZE:				g_engine->m_console->AddLine("WSAEMSGSIZE: Message too long.", DevConsole::COLOR_ERROR);										break;
		case WSAEPROTOTYPE:				g_engine->m_console->AddLine("WSAEPROTOTYPE: Protocol wrong type for socket.", DevConsole::COLOR_ERROR);						break;
		case WSAENOPROTOOPT:			g_engine->m_console->AddLine("WSAENOPROTOOPT: Bad protocol option.", DevConsole::COLOR_ERROR);									break;
		case WSAEPROTONOSUPPORT:		g_engine->m_console->AddLine("WSAEPROTONOSUPPORT: Protocol not supported.", DevConsole::COLOR_ERROR);							break;
		case WSAESOCKTNOSUPPORT:		g_engine->m_console->AddLine("WSAESOCKTNOSUPPORT: Socket type not supported.", DevConsole::COLOR_ERROR);						break;
		case WSAEOPNOTSUPP:				g_engine->m_console->AddLine("WSAEOPNOTSUPP: Operation not supported.", DevConsole::COLOR_ERROR);								break;
		case WSAEPFNOSUPPORT:			g_engine->m_console->AddLine("WSAEPFNOSUPPORT: Protocol family not supported.", DevConsole::COLOR_ERROR);						break;
		case WSAEAFNOSUPPORT:			g_engine->m_console->AddLine("WSAEAFNOSUPPORT: Address family not supported by protocol family.", DevConsole::COLOR_ERROR);		break;
		case WSAEADDRINUSE:				g_engine->m_console->AddLine("WSAEADDRINUSE: Address already in use.", DevConsole::COLOR_ERROR);								break;
		case WSAEADDRNOTAVAIL:			g_engine->m_console->AddLine("WSAEADDRNOTAVAIL: Cannot assign requested address.", DevConsole::COLOR_ERROR);					break;
		case WSAENETDOWN:				g_engine->m_console->AddLine("WSAENETDOWN: Network is down.", DevConsole::COLOR_ERROR);											break;
		case WSAENETUNREACH:			g_engine->m_console->AddLine("WSAENETUNREACH: Network is unreachable.", DevConsole::COLOR_ERROR);								break;
		case WSAENETRESET:				g_engine->m_console->AddLine("WSAENETRESET: Network dropped connection on reset.", DevConsole::COLOR_ERROR);					break;
		case WSAECONNABORTED:			g_engine->m_console->AddLine("WSAECONNABORTED: Software caused connection abort.", DevConsole::COLOR_ERROR);					break;
		case WSAECONNRESET:				g_engine->m_console->AddLine("WSAECONNRESET: Connection reset by peer.", DevConsole::COLOR_ERROR);								break;
		case WSAENOBUFS:				g_engine->m_console->AddLine("WSAENOBUFS: No buffer space available.", DevConsole::COLOR_ERROR);								break;
		case WSAEISCONN:				g_engine->m_console->AddLine("WSAEISCONN: Socket is already connected.", DevConsole::COLOR_ERROR);								break;
		case WSAENOTCONN:				g_engine->m_console->AddLine("WSAENOTCONN: Socket is not connected.", DevConsole::COLOR_ERROR);									break;
		case WSAESHUTDOWN:				g_engine->m_console->AddLine("WSAESHUTDOWN: Cannot send after socket shutdown.", DevConsole::COLOR_ERROR);						break;
		case WSAETOOMANYREFS:			g_engine->m_console->AddLine("WSAETOOMANYREFS: Too many references.", DevConsole::COLOR_ERROR);									break;
		case WSAETIMEDOUT:				g_engine->m_console->AddLine("WSAETIMEDOUT: Connection timed out.", DevConsole::COLOR_ERROR);									break;
		case WSAECONNREFUSED:			g_engine->m_console->AddLine("WSAECONNREFUSED: Connection refused.", DevConsole::COLOR_ERROR);									break;
		case WSAELOOP:					g_engine->m_console->AddLine("WSAELOOP: Cannot translate name.", DevConsole::COLOR_ERROR);										break;
		case WSAENAMETOOLONG:			g_engine->m_console->AddLine("WSAENAMETOOLONG: Name too long.", DevConsole::COLOR_ERROR);										break;
		case WSAEHOSTDOWN:				g_engine->m_console->AddLine("WSAEHOSTDOWN: Host is down.", DevConsole::COLOR_ERROR);											break;
		case WSAEHOSTUNREACH:			g_engine->m_console->AddLine("WSAEHOSTUNREACH: No route to host.", DevConsole::COLOR_ERROR);									break;
		case WSAENOTEMPTY:				g_engine->m_console->AddLine("WSAENOTEMPTY: Directory not empty.", DevConsole::COLOR_ERROR);									break;
		case WSAEPROCLIM:				g_engine->m_console->AddLine("WSAEPROCLIM: Too many processes.", DevConsole::COLOR_ERROR);										break;
		case WSAEUSERS:					g_engine->m_console->AddLine("WSAEUSERS: User quota exceeded.", DevConsole::COLOR_ERROR);										break;
		case WSAEDQUOT:					g_engine->m_console->AddLine("WSAEDQUOT: Disk quota exceeded.", DevConsole::COLOR_ERROR);										break;
		case WSAESTALE:					g_engine->m_console->AddLine("WSAESTALE: Stale file handle reference.", DevConsole::COLOR_ERROR);								break;
		case WSAEREMOTE:				g_engine->m_console->AddLine("WSAEREMOTE: Item is remote.", DevConsole::COLOR_ERROR);											break;

		case WSASYSNOTREADY:			g_engine->m_console->AddLine("WSASYSNOTREADY: Network subsystem is unavailable.", DevConsole::COLOR_ERROR);						break;
		case WSAVERNOTSUPPORTED:		g_engine->m_console->AddLine("WSAVERNOTSUPPORTED: Winsock.dll version out of range.", DevConsole::COLOR_ERROR);					break;
		case WSANOTINITIALISED:			g_engine->m_console->AddLine("WSANOTINITIALISED: Successful WSAStartup not yet performed.", DevConsole::COLOR_ERROR);			break;
		case WSAEDISCON:				g_engine->m_console->AddLine("WSAEDISCON: Graceful shutdown in progress.", DevConsole::COLOR_ERROR);							break;
		case WSAENOMORE:				g_engine->m_console->AddLine("WSAENOMORE: No more results.", DevConsole::COLOR_ERROR);											break;
		case WSAECANCELLED:				g_engine->m_console->AddLine("WSAECANCELLED: Call has been canceled.", DevConsole::COLOR_ERROR);								break;
		case WSAEINVALIDPROCTABLE:		g_engine->m_console->AddLine("WSAEINVALIDPROCTABLE: Procedure call table is invalid.", DevConsole::COLOR_ERROR);				break;
		case WSAEINVALIDPROVIDER:		g_engine->m_console->AddLine("WSAEINVALIDPROVIDER: Service provider is invalid.", DevConsole::COLOR_ERROR);						break;
		case WSAEPROVIDERFAILEDINIT:	g_engine->m_console->AddLine("WSAEPROVIDERFAILEDINIT: Service provider failed to initialize.", DevConsole::COLOR_ERROR);		break;
		case WSASYSCALLFAILURE:			g_engine->m_console->AddLine("WSASYSCALLFAILURE: System call failure.", DevConsole::COLOR_ERROR);								break;
		case WSASERVICE_NOT_FOUND:		g_engine->m_console->AddLine("WSASERVICE_NOT_FOUND: Service not found.", DevConsole::COLOR_ERROR);								break;
		case WSATYPE_NOT_FOUND:			g_engine->m_console->AddLine("WSATYPE_NOT_FOUND: Class type not found.", DevConsole::COLOR_ERROR);								break;
		case WSA_E_NO_MORE:				g_engine->m_console->AddLine("WSA_E_NO_MORE: No more results.", DevConsole::COLOR_ERROR);										break;
		case WSA_E_CANCELLED:			g_engine->m_console->AddLine("WSA_E_CANCELLED: Call was canceled.", DevConsole::COLOR_ERROR);									break;
		case WSAEREFUSED:				g_engine->m_console->AddLine("WSAEREFUSED: Database query was refused.", DevConsole::COLOR_ERROR);								break;

		case WSAHOST_NOT_FOUND:			g_engine->m_console->AddLine("WSAHOST_NOT_FOUND: Host not found.", DevConsole::COLOR_ERROR);									break;
		case WSATRY_AGAIN:				g_engine->m_console->AddLine("WSATRY_AGAIN: Nonauthoritative host not found.", DevConsole::COLOR_ERROR);						break;
		case WSANO_RECOVERY:			g_engine->m_console->AddLine("WSANO_RECOVERY: This is a nonrecoverable error.", DevConsole::COLOR_ERROR);						break;
		case WSANO_DATA:				g_engine->m_console->AddLine("WSANO_DATA: Valid name, no data record of requested type.", DevConsole::COLOR_ERROR);				break;

		case WSA_QOS_RECEIVERS:			g_engine->m_console->AddLine("WSA_QOS_RECEIVERS: QoS receivers.", DevConsole::COLOR_ERROR);										break;
		case WSA_QOS_SENDERS:			g_engine->m_console->AddLine("WSA_QOS_SENDERS: QoS senders.", DevConsole::COLOR_ERROR);											break;
		case WSA_QOS_NO_SENDERS:		g_engine->m_console->AddLine("WSA_QOS_NO_SENDERS: No QoS senders.", DevConsole::COLOR_ERROR);									break;
		case WSA_QOS_NO_RECEIVERS:		g_engine->m_console->AddLine("WSA_QOS_NO_RECEIVERS: QoS no receivers.", DevConsole::COLOR_ERROR);								break;
		case WSA_QOS_REQUEST_CONFIRMED:	g_engine->m_console->AddLine("WSA_QOS_REQUEST_CONFIRMED: QoS request confirmed.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_ADMISSION_FAILURE:	g_engine->m_console->AddLine("WSA_QOS_ADMISSION_FAILURE: QoS admission error.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_POLICY_FAILURE:	g_engine->m_console->AddLine("WSA_QOS_POLICY_FAILURE: QoS policy failure.", DevConsole::COLOR_ERROR);							break;
		case WSA_QOS_BAD_STYLE:			g_engine->m_console->AddLine("WSA_QOS_BAD_STYLE: QoS bad style.", DevConsole::COLOR_ERROR);										break;
		case WSA_QOS_BAD_OBJECT:		g_engine->m_console->AddLine("WSA_QOS_BAD_OBJECT: QoS bad object.", DevConsole::COLOR_ERROR);									break;
		case WSA_QOS_TRAFFIC_CTRL_ERROR:g_engine->m_console->AddLine("WSA_QOS_TRAFFIC_CTRL_ERROR: QoS traffic control error.", DevConsole::COLOR_ERROR);				break;
		case WSA_QOS_GENERIC_ERROR:		g_engine->m_console->AddLine("WSA_QOS_GENERIC_ERROR: QoS generic error.", DevConsole::COLOR_ERROR);								break;
		case WSA_QOS_ESERVICETYPE:		g_engine->m_console->AddLine("WSA_QOS_ESERVICETYPE: QoS service type error.", DevConsole::COLOR_ERROR);							break;
		case WSA_QOS_EFLOWSPEC:			g_engine->m_console->AddLine("WSA_QOS_EFLOWSPEC: QoS flowspec error.", DevConsole::COLOR_ERROR);								break;
		case WSA_QOS_EPROVSPECBUF:		g_engine->m_console->AddLine("WSA_QOS_EPROVSPECBUF: Invalid QoS provider buffer.", DevConsole::COLOR_ERROR);					break;
		case WSA_QOS_EFILTERSTYLE:		g_engine->m_console->AddLine("WSA_QOS_EFILTERSTYLE: Invalid QoS filter style.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_EFILTERTYPE:		g_engine->m_console->AddLine("WSA_QOS_EFILTERTYPE: Invalid QoS filter type.", DevConsole::COLOR_ERROR);							break;
		case WSA_QOS_EFILTERCOUNT:		g_engine->m_console->AddLine("WSA_QOS_EFILTERCOUNT: Incorrect QoS filter count.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_EOBJLENGTH:		g_engine->m_console->AddLine("WSA_QOS_EOBJLENGTH: Invalid QoS object length.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_EFLOWCOUNT:		g_engine->m_console->AddLine("WSA_QOS_EFLOWCOUNT: Incorrect QoS flow count.", DevConsole::COLOR_ERROR);							break;
		case WSA_QOS_EUNKOWNPSOBJ:		g_engine->m_console->AddLine("WSA_QOS_EUNKOWNPSOBJ: Unrecognized QoS object.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_EPOLICYOBJ:		g_engine->m_console->AddLine("WSA_QOS_EPOLICYOBJ: Invalid QoS policy object.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_EFLOWDESC:			g_engine->m_console->AddLine("WSA_QOS_EFLOWDESC: Invalid QoS flow descriptor.", DevConsole::COLOR_ERROR);						break;
		case WSA_QOS_EPSFLOWSPEC:		g_engine->m_console->AddLine("WSA_QOS_EPSFLOWSPEC: Invalid QoS provider-specific flowspec.", DevConsole::COLOR_ERROR);			break;
		case WSA_QOS_EPSFILTERSPEC:		g_engine->m_console->AddLine("WSA_QOS_EPSFILTERSPEC: Invalid QoS provider-specific filterspec.", DevConsole::COLOR_ERROR);		break;
		case WSA_QOS_ESDMODEOBJ:		g_engine->m_console->AddLine("WSA_QOS_ESDMODEOBJ: Invalid QoS shape discard mode object.", DevConsole::COLOR_ERROR);			break;
		case WSA_QOS_ESHAPERATEOBJ:		g_engine->m_console->AddLine("WSA_QOS_ESHAPERATEOBJ: Invalid QoS shaping rate object.", DevConsole::COLOR_ERROR);				break;
		case WSA_QOS_RESERVED_PETYPE:	g_engine->m_console->AddLine("WSA_QOS_RESERVED_PETYPE: Reserved policy QoS element type.", DevConsole::COLOR_ERROR);			break;

		default:						g_engine->m_console->AddLine("UNKNOWN WINSOCK ERROR: Unknown or unhandled error code.", DevConsole::COLOR_ERROR);				break;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::QueueRemoteCommand(std::string const& commandText)
{
	for (char character : commandText)
	{
		m_sendingBuffer.push_back(character);
	}
	m_sendingBuffer.push_back('\n');
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::SendRemoteCommand(std::string const& commandText)
{
	bool hasConnection = false;

	if (m_networkState == NET_STATE_CLIENT_CONNECTED && m_clientSocket != 0)
	{
		hasConnection = true;
	}

	if (m_networkState == NET_STATE_SERVER_LISTENING && m_serverClientSocket != 0)
	{
		hasConnection = true;
	}

	if (!hasConnection)
	{
		g_engine->m_console->AddLine("RemoteCmd failed: No connected remote computer", DevConsole::COLOR_ERROR);
		return;
	}

	QueueRemoteCommand(commandText);
	g_engine->m_console->AddLine("[Network] Queue remote command: " + commandText, DevConsole::COLOR_INFO_MINOR);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::SendRemoteCommand_Console(std::string const& consoleLine)
{
	std::string const commandArgument = "cmd=";
	size_t commandArgumentPosition = consoleLine.find(commandArgument);

	if (commandArgumentPosition == std::string::npos)
	{
		g_engine->m_console->AddLine("Incorrect Usage: RemoteCmd cmd=<commandName> [key=value]", DevConsole::COLOR_ERROR);
		g_engine->m_console->AddLine("Example: RemoteCmd cmd=Echo text=\"hello world\"", DevConsole::COLOR_INFO_MAJOR);
		return;
	}

	size_t commandStartPosition = commandArgumentPosition + commandArgument.length();
	std::string remoteCommandText = consoleLine.substr(commandStartPosition);

	if (remoteCommandText.empty())
	{
		g_engine->m_console->AddLine("RemoteCmd failed: command text is empty.", DevConsole::COLOR_ERROR);
		return;
	}

	SendRemoteCommand(remoteCommandText);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::ExecuteReceivedRemoteCommand(std::string const& commandText, char const* debugName)
{
	std::string finalCommandText = commandText;
	finalCommandText += " remote=true";

	if (g_engine && g_engine->m_console)
	{
		g_engine->m_console->AddLine(Stringf("[%s] Executing remote command: %s", debugName, finalCommandText.c_str()), DevConsole::COLOR_INFO_MINOR);
		g_engine->m_console->Execute(finalCommandText);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::ProcessReceivedCommandBuffer(char const* debugName)
{
	while (!m_receivingBuffer.empty())
	{
		bool foundNewline = false;

		for (char character : m_receivingBuffer)
		{
			if (character == '\n')
			{
				foundNewline = true;
				break;
			}
		}

		if (!foundNewline)
		{
			return;
		}

		std::string commandText;

		while (!m_receivingBuffer.empty())
		{
			char character = m_receivingBuffer.front();
			m_receivingBuffer.pop_front();

			if (character == '\n')
			{
				break;
			}

			if (character != '\r')
			{
				commandText.push_back(character);
			}
		}

		if (!commandText.empty())
		{
			ExecuteReceivedRemoteCommand(commandText, debugName);
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void NetworkSystem::RequestDisconnectAfterSend()
{
	bool hasConnectedSocket = false;

	if (m_networkState == NET_STATE_CLIENT_CONNECTED && m_clientSocket != 0)
	{
		hasConnectedSocket = true;
	}

	if (m_networkState == NET_STATE_SERVER_LISTENING && m_serverClientSocket != 0)
	{
		hasConnectedSocket = true;
	}

	if (!hasConnectedSocket)
	{
		m_shouldDisconnectAfterSend = false;
		return;
	}

	m_shouldDisconnectAfterSend = true;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
bool NetworkSystem::HasPendingSendData() const
{
	return !m_sendingBuffer.empty();
}