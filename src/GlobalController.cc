/*
 * GlobalController.cc
 *
 *  Created on: 2026年4月7日
 *      Author: Jasper
 */

#include <omnetpp.h>
#include "inet/mobility/contract/IMobility.h"
#include "ZmqNode.h" // 引入通信模块的头文件

using namespace omnetpp;

class GlobalController : public cSimpleModule {
  private:
    cMessage *timerMsg = nullptr;
    ZmqNode *zmqNode = nullptr; // 指向 ZmqNode 的指针

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};

Define_Module(GlobalController);

void GlobalController::initialize() {
    // 获取同级网络中的 ZmqNode 模块的指针
    cModule *zmqModule = getParentModule()->getSubmodule("node");
    if (zmqModule) {
        zmqNode = check_and_cast<ZmqNode *>(zmqModule);
    } else {
        throw cRuntimeError("GlobalController: 找不到名为 'node' 的 ZmqNode 模块！");
    }

    // 设置定时器，每 1 秒采集一次数据给 Python
    timerMsg = new cMessage("collectState");
    scheduleAt(simTime() + 1.0, timerMsg);
}

void GlobalController::handleMessage(cMessage *msg) {
    if (msg == timerMsg) {
        // 假设你有 5 架无人机
        std::string stateData = "cjtest Timestamp: " + simTime().str() + " | ";
        cModule *ugv = getParentModule()->getSubmodule("ugv", 0);
        for (int i = 0; i < 5; i++) {
            cModule *uav = getParentModule()->getSubmodule("uav", i);
            if (uav) {
                // 1. 获取移动模块和当前坐标
                auto mobility = check_and_cast<inet::IMobility *>(uav->getSubmodule("mobility"));
                inet::Coord pos = mobility->getCurrentPosition();

                // 2. 准备给 3D 界面用的多行字符串 (带有 \n)
                char displayText[128];
                sprintf(displayText, "X:%.1f Y:%.1f Z:%.1f", pos.x, pos.y, pos.z);

                // 修改 3D 模型的显示标签
                uav->getDisplayString().setTagArg("t", 0, displayText);
                uav->getDisplayString().setTagArg("t", 1, "t");

                // 3. 准备发给 Python 的单行数据字符串 (不带换行符)
                char logText[128];
                sprintf(logText, "uav[%d]:(%.1f,%.1f,%.1f)", i, pos.x, pos.y, pos.z);

                // 将单行数据拼接到总的 stateData 中
                stateData += std::string(logText) + " | ";
            }
        }
        auto mobility = check_and_cast<inet::IMobility *>(ugv->getSubmodule("mobility"));
        inet::Coord pos = mobility->getCurrentPosition();
        char logText[128];
        sprintf(logText, "ugv[0]:(%.1f,%.1f,%.1f)", pos.x, pos.y, pos.z);
        stateData += std::string(logText) + " | ";

        // 4. 将拼接好的长字符串打印在 OMNeT++ 控制台，方便调试
        EV << "采集完毕准备发送: " << stateData << std::endl;

//        // 1. 采集第一架无人机的坐标作为演示
//        std::string stateData = "Timestamp: " + simTime().str() + " | ";
//
//        cModule *uav0 = getParentModule()->getSubmodule("uav", 0);
//        if (uav0) {
//            auto mobility = check_and_cast<inet::IMobility *>(uav0->getSubmodule("mobility"));
//            inet::Coord pos = mobility->getCurrentPosition();
//
//            char posStr[128];
//            sprintf(posStr, "UAV[0] Position -> X:%.1f, Y:%.1f, Z:%.1f", pos.x, pos.y, pos.z);
//            stateData += posStr;
//        }


        // 2. 将采集到的状态数据直接交给 ZmqNode 发送
        EV << "GlobalController: 准备发送数据 -> " << stateData << std::endl;
        std::string pythonReply = zmqNode->requestPython(stateData);

        // 3. 处理 Python 返回的决策 (比如后续在这里修改路由表或航点)
        EV << "GlobalController: 收到 Python 决策 -> " << pythonReply << std::endl;

        // 再次调度
        scheduleAt(simTime() + 1.0, timerMsg);
    }
}

void GlobalController::finish() {
    cancelAndDelete(timerMsg);
}


