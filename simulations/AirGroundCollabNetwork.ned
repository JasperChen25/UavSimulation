//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
//

package zmqdemo2.simulations;

import inet.node.inet.AdhocHost;
import inet.node.inet.ManetRouter;
import zmqdemo2.ZmqNode;
import zmqdemo2.GlobalController; // 引入全局控制器
// 引入纯 OSG 场景可视化器，而不是 osgEarth
import inet.visualizer.common.IntegratedVisualizer;//渲染器

// 1. 导入无线电介质模块
import inet.physicallayer.wireless.apsk.packetlevel.ApskScalarRadioMedium;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;

// 1. 导入物理环境模块
import inet.environment.common.PhysicalEnvironment;

network AirGroundCollabNetwork
{
    parameters:
        @display("bgb=10000,10000;1000;bgi=background/terrain,s");
    submodules:
        // 3D 场景基础配置
        visualizer: IntegratedVisualizer {
            @display("p=100,50");
        }

        // 2. 实例化无线电介质（注意：名字必须严格叫 radioMedium，因为底层网卡是按这个名字去寻找的）
        radioMedium: ApskScalarRadioMedium {
            @display("p=100,150");
        }

//        // 2. 实例化物理环境
//        physicalEnvironment: PhysicalEnvironment {
//            @display("p=100,250");
//        }

// 2. 实例化 IP 配置器
        configurator: Ipv4NetworkConfigurator {
            @display("p=100,200");
        }
        // 无人机群 (例如 5 架)
        uav[5]: ManetRouter {
            @display("i=misc/drone");
        }
        // 地面无人车 (例如 2 辆)
        ugv[1]: ManetRouter {
            @display("i=misc/car");
        }
        // 通信组件 (负责 ZMQ)
        node: ZmqNode {
            @display("p=100,350");
        }

        // 业务组件 (负责 INET 状态采集)
        controller: GlobalController {
            @display("p=100,450");
        }
}