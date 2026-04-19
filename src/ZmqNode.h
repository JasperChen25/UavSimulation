/*
 * ZmqNode.h
 *
 *  Created on: 2026年4月7日
 *      Author: Jasper
 */

#ifndef __ZMQNODE_H_
#define __ZMQNODE_H_

#include <omnetpp.h>
#include <zmq.hpp>
#include <string>

using namespace omnetpp;

class ZmqNode : public cSimpleModule {
  private:
    zmq::context_t *zmqContext = nullptr;
    zmq::socket_t *zmqSocket = nullptr;

  protected:
    virtual void initialize() override;
    virtual void finish() override;

  public:
    // 提供给其他模块调用的公共接口
    std::string requestPython(const std::string& requestData);
};

#endif
