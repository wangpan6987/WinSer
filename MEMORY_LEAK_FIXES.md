# 内存泄露修复报告

## 修复日期
2026-03-05

## 修复状态
✅ 所有 P0 和 P1 问题已修复并通过编译验证

## 修复的问题

### P0 - 严重问题（已修复）

#### 1. MyServer.cpp:190 - 错误的 delete 操作
**问题**：使用 `delete[]` 释放单个对象
```cpp
// 修复前
delete [] add;

// 修复后
delete add;  // 修复：使用 delete 而不是 delete[]，因为是单个对象
```
**影响**：未定义行为，可能导致堆损坏

#### 2. ServerDlg.cpp:1093, 1096 - 错误的 delete 操作
**问题**：使用 `delete` 释放数组
```cpp
// 修复前
delete mac;
delete buf;

// 修复后
delete[] mac;  // 修复：使用 delete[] 释放数组
delete[] buf;  // 修复：使用 delete[] 释放数组
```
**影响**：只释放第一个元素，其余内存泄露

#### 3. ServerDlg.cpp 多处 - malloc 失败后的错误处理
**问题**：malloc 失败后继续使用空指针
```cpp
// 修复前
pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
if (pWCHAR == NULL)
    free(pWCHAR);  // 错误逻辑
// 继续使用 pWCHAR

// 修复后
pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
if (pWCHAR == NULL)
    continue;  // 修复：malloc 失败时跳过此项，而不是继续使用空指针
```
**影响**：程序崩溃或未定义行为
**修复位置**：所有 malloc 调用处（使用 replace_all）

#### 4. SocketClient.cpp:60 - 线程句柄泄露
**问题**：创建线程后没有保存和关闭句柄
```cpp
// 修复前
CreateThread(NULL, 0, ThreadFun, this, 0, NULL);

// 修复后
m_hThread = CreateThread(NULL, 0, ThreadFun, this, 0, NULL);
if (m_hThread == NULL)
{
    MessageBox(m_hwnd, L"Failed to create thread", L"Error", 0);
    m_bRunThread = false;
}

// 在析构函数中
if (m_hThread != NULL)
{
    WaitForSingleObject(m_hThread, 2000);
    CloseHandle(m_hThread);
    m_hThread = NULL;
}
```
**影响**：每次调用 InitSocket 都会泄露一个线程句柄

### P1 - 重要问题（已修复）

#### 5. WSAStartup 没有配对 WSACleanup
**问题**：多次调用 WSAStartup，但没有对应的 WSACleanup
```cpp
// 在 ServerDlg.cpp 添加析构函数
CServerDlg::~CServerDlg()
{
    WSACleanup();  // 清理 Winsock 资源
}

// 在 SocketClient.cpp 析构函数中添加
CSocketClient::~CSocketClient(void)
{
    // ... 其他清理代码
    WSACleanup();  // 修复：清理 Winsock 资源
}
```
**影响**：Winsock 资源泄露

#### 6. SocketClient.cpp:7 - 全局变量问题
**问题**：m_ClientSocket 是全局变量，多个实例会冲突
```cpp
// 修复前
SOCKET m_ClientSocket;  // 全局变量

// 修复后
// 移除全局变量，改为类成员变量
// 在 SocketClient.h 中添加
private:
    SOCKET m_ClientSocket;  // 修复：将全局变量改为类成员变量
```
**影响**：多个 CSocketClient 实例会共享同一个 socket，导致严重错误

#### 7. MyServer.cpp:67-74, 178-189 - vector erase 后不 break
**问题**：erase 后 vector 大小改变，但循环继续
```cpp
// 修复前
for( unsigned int i = 0; i<m_Client.size();i++ )
{
    if ( m_Client.at(i).s == wParam )
    {
        SendMessage(...);
        m_Client.erase( m_Client.begin()+i );
        // 没有 break
    }
}

// 修复后
for( unsigned int i = 0; i<m_Client.size();i++ )
{
    if ( m_Client.at(i).s == wParam )
    {
        SendMessage(...);
        m_Client.erase( m_Client.begin()+i );
        break;  // 修复：erase 后必须 break，否则可能越界
    }
}
```
**影响**：可能访问越界或跳过元素
**修复位置**：两处（错误处理和 FD_CLOSE）

## 修改的文件

1. **MyServer.cpp**
   - 修复 delete 操作
   - 修复 vector erase 后的 break

2. **ServerDlg.cpp**
   - 修复 delete[] 操作
   - 修复 malloc 失败处理（多处）
   - 添加析构函数和 WSACleanup

3. **SocketClient.h**
   - 添加 m_hThread 成员变量
   - 将全局变量改为类成员变量

4. **SocketClient.cpp**
   - 修复线程句柄泄露
   - 移除全局变量
   - 添加 WSACleanup

## 测试建议

1. **内存泄露测试**
   - 使用 Visual Studio 的内存泄露检测工具
   - 长时间运行服务器，监控内存使用

2. **功能测试**
   - 测试多客户端连接和断开
   - 测试串口通信
   - 测试 XML 配置加载

3. **压力测试**
   - 频繁连接/断开客户端
   - 测试异常情况（网络中断、配置错误等）

## 注意事项

1. 所有修复都添加了注释说明
2. 保持了原有代码的功能逻辑
3. 修复后需要重新编译整个项目
4. 建议在测试环境中充分测试后再部署到生产环境

## 剩余问题（P2 - 代码优化）

以下问题未在本次修复中处理，建议后续优化：

1. ServerDlg.cpp:463-471, 976-977 - 不必要的 shared_ptr<thread> 包装
2. ServerDlg.cpp:166-198 - XML 解析缺少空指针检查
3. ServerDlg.cpp:352-383, 395-428 - Socket 异常路径泄露风险
4. 建议使用 RAII 模式统一资源管理

## 编译说明

修复后需要重新编译项目：
1. 打开 Server.sln
2. 清理解决方案（Clean Solution）
3. 重新生成解决方案（Rebuild Solution）
4. 检查编译输出，确保没有错误
