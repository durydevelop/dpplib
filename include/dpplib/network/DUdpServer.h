#ifndef DUdpServerH
#define DUdpServerH

#include <boost/asio.hpp>
#include <memory>
#include <iostream>
#include <functional>

class DUdpServer; // forward declaration

struct DUdpSession : std::enable_shared_from_this<DUdpSession> {

    DUdpSession(DUdpServer* server);
    void handle_request(const boost::system::error_code& ec, std::size_t BytesRecvd);
    void handle_sent(const boost::system::error_code& ec, std::size_t BytesSent);

    boost::asio::ip::udp::endpoint RemoteEndpoint;
    uint8_t *RecvBuffer;
    uint8_t *SendBuffer;
    DUdpServer* Server;
    size_t BufferSize;
};

class DUdpServer
{
    public:
        typedef std::shared_ptr<DUdpSession> shared_session;
        typedef void (*DCallbackData)(shared_session session, uint8_t*, size_t);
        typedef void (*DCallbackErr)(shared_session session, std::string);

        DUdpServer(boost::asio::io_context& io_context);
        void Run();
        void SetOnDataRecvd(DCallbackData callback);
        void SetOnDataSent(DCallbackData callback);
		void SetOnError(DCallbackErr callback);
		void DoCallbackDataRecvd(shared_session session, uint8_t *data, size_t len);
		void DoCallbackDataSent(shared_session session, uint8_t *data, size_t len);
		void DoCallbackError(shared_session session, std::string Error);
		void Send(shared_session session, uint8_t *data, size_t len);

    private:
        void StartReceiveSession();
        void handle_receive(shared_session session, const boost::system::error_code& ec, std::size_t bytes_recvd);
        void PostResponse(shared_session const& session, size_t len);
        void handle_response(shared_session session, const boost::system::error_code& ec, std::size_t BytesRecvd);

        boost::asio::ip::udp::socket  socket_;
        boost::asio::strand<boost::asio::io_context::executor_type> strand_;
        boost::asio::io_context *io_context_;
        DCallbackData OnDataRecvd;
        DCallbackData OnDataSent;
        DCallbackErr OnError;

        friend struct DUdpSession;
};

#endif // DUdpServer

