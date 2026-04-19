#include "ZmqNode.h"

Define_Module(ZmqNode);

void ZmqNode::initialize() {
    zmqContext = new zmq::context_t(1);
    zmqSocket = new zmq::socket_t(*zmqContext, ZMQ_REQ);

    EV << "ZmqNode: 正在连接到 Python 端..." << std::endl;
    zmqSocket->connect("tcp://localhost:5555");
}

std::string ZmqNode::requestPython(const std::string& requestData) {
    // 1. 发送请求
    zmq::message_t request(requestData.size());
    memcpy(request.data(), requestData.c_str(), requestData.size());
    zmqSocket->send(request, zmq::send_flags::none);

    // 2. 阻塞接收 Python 的响应
    zmq::message_t reply;
    auto res = zmqSocket->recv(reply, zmq::recv_flags::none);

    if (res) {
        return std::string(static_cast<char*>(reply.data()), reply.size());
    }
    return "Error: No reply";
}

void ZmqNode::finish() {
    zmqSocket->close();
    delete zmqSocket;
    delete zmqContext;
}
