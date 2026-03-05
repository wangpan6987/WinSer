# Socket 服务器项目

## 项目简介

这是一个基于 Windows 平台的 Socket 服务器应用程序，使用 MFC (Microsoft Foundation Class) 框架开发。该服务器支持多客户端连接管理、串口通信以及基于 XML 的配置管理。

## 主要功能

- **多客户端连接管理**：支持多个客户端同时连接到服务器
- **Socket 通信**：基于 Windows Socket API 实现的网络通信
- **串口通信**：支持串口设备的数据收发
- **XML 配置管理**：使用 tinyxml2 库解析和管理配置文件
- **图形化界面**：基于 MFC 对话框的用户界面
- **客户端信息管理**：记录客户端 IP、MAC 地址等信息

## 项目结构

```
Server - 20251102/
├── Server/                    # 源代码目录
│   ├── Server.cpp            # 应用程序主文件
│   ├── Server.h              # 应用程序主头文件
│   ├── ServerDlg.cpp         # 主对话框实现
│   ├── ServerDlg.h           # 主对话框头文件
│   ├── MyServer.cpp          # 服务器核心实现
│   ├── MyServer.h            # 服务器核心头文件
│   ├── SocketClient.cpp      # Socket 客户端管理
│   ├── SocketClient.h        # Socket 客户端头文件
│   ├── SerialPort.cpp        # 串口通信实现
│   ├── SerialPort.h          # 串口通信头文件
│   ├── Global.cpp            # 全局函数实现
│   ├── Global.h              # 全局函数头文件
│   ├── tinyxml2/             # XML 解析库
│   │   ├── tinyxml2.cpp
│   │   └── tinyxml2.h
│   ├── res/                  # 资源文件目录
│   └── Server.vcxproj        # Visual Studio 项目文件
├── Bin/                       # 可执行文件和配置目录
│   ├── Server.exe            # 编译后的可执行文件
│   ├── Config.xml            # 客户端配置文件
│   └── com.xml               # 串口配置文件
└── Server.sln                 # Visual Studio 解决方案文件
```

## 开发环境要求

- **操作系统**：Windows 7 及以上版本
- **开发工具**：Visual Studio 2010 或更高版本
- **框架**：MFC (Microsoft Foundation Class)
- **编译器**：MSVC (Microsoft Visual C++)

## 依赖库

- **tinyxml2**：用于 XML 文件的解析和生成
- **Windows Socket API**：用于网络通信
- **MFC 库**：用于图形界面开发

## 配置文件说明

### Config.xml
存储客户端信息的配置文件，包含以下字段：

```xml
<?xml version="1.0" encoding="gb2312"?>
<Exhibitions>
    <exhibition>
        <name>客户端名称</name>
        <ip>192.168.1.27</ip>
        <ProjectorIP>投影仪IP地址</ProjectorIP>
        <MAC>MAC地址</MAC>
    </exhibition>
</Exhibitions>
```

### com.xml
串口通信配置文件

## 编译说明

1. 使用 Visual Studio 打开 `Server.sln` 解决方案文件
2. 选择编译配置（Debug 或 Release）
3. 点击"生成解决方案"进行编译
4. 编译成功后，可执行文件将生成在 `Bin` 目录下

## 使用说明

1. 运行 `Bin/Server.exe` 启动服务器
2. 在图形界面中配置服务器端口
3. 点击"启动服务器"按钮开始监听
4. 服务器将自动接受客户端连接
5. 可以通过界面查看已连接的客户端信息

## 核心类说明

### CMyServer
服务器核心类，负责：
- Socket 初始化和监听
- 客户端连接管理
- 消息收发处理

### CSocketClient
客户端管理类，负责：
- 单个客户端连接的维护
- 客户端数据的收发

### CSerialPort
串口通信类，负责：
- 串口的打开和关闭
- 串口数据的读写

### 修复问题
 1. 修复：
    - MyServer.cpp:190 改为 delete add;
    - ServerDlg.cpp:1093, 1096 改为 delete[] mac; 和 delete[] buf;
    - 添加 WSACleanup 调用
  2. 重要修复：
    - 修复 malloc 失败后的错误处理逻辑
    - 保存并关闭 CreateThread 返回的句柄
  3. 代码优化：
    - 移除不必要的 shared_ptr 包装
    - 统一资源管理方式，建议使用 RAII 模式

## 注意事项

- 确保防火墙允许程序访问网络
- 配置文件使用 GB2312 编码
- 运行前请检查端口是否被占用
- 建议在局域网环境下使用

## 许可证

本项目仅供学习和研究使用。

## 联系方式

如有问题或建议，请联系项目维护者。
