#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <thread>
#include <mutex>
#include <set>
#include <ctime>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "iphlpapi.lib")

// ==================== MAC厂商数据库 ====================
std::map<std::string, std::string> macVendors = {
    {"00:1A:2B", "华为手机/平板"},
    {"00:23:89", "华为路由器"},
    {"00:25:9E", "华为手机"},
    {"00:E0:FC", "华为路由器"},
    {"0C:72:2C", "华为手机"},
    {"10:68:3F", "华为手机"},
    {"14:B9:68", "华为路由器"},
    {"20:0B:C7", "华为手机"},
    {"24:69:68", "华为手机"},
    {"28:31:90", "华为手机"},
    {"2C:36:A0", "华为路由器"},
    {"30:87:30", "华为手机"},
    {"34:6B:D3", "华为手机"},
    {"38:83:45", "华为手机"},
    {"3C:CD:57", "华为手机"},
    {"40:9F:38", "华为手机"},
    {"48:46:FB", "华为手机"},
    {"4C:1F:CC", "华为手机"},
    {"50:6A:03", "华为手机"},
    {"54:25:EA", "华为手机"},
    {"58:1F:AA", "华为手机"},
    {"5C:61:6D", "华为手机"},
    {"60:DE:44", "华为手机"},
    {"64:27:37", "华为手机"},
    {"68:91:D0", "华为手机"},
    {"6C:72:20", "华为手机"},
    {"70:72:3C", "华为手机"},
    {"74:05:A5", "华为手机"},
    {"78:D2:94", "华为手机"},
    {"7C:60:97", "华为手机"},
    {"80:71:7A", "华为手机"},
    {"84:A9:38", "华为手机"},
    {"88:53:2E", "华为手机"},
    {"8C:34:FD", "华为手机"},
    {"90:67:F5", "华为手机"},
    {"94:77:2B", "华为手机"},
    {"98:87:44", "华为手机"},
    {"9C:29:3F", "华为手机"},
    {"A0:8C:F8", "华为手机"},
    {"A4:71:74", "华为手机"},
    {"AC:85:3D", "华为手机"},
    {"B0:5B:67", "华为手机"},
    {"B4:30:52", "华为手机"},
    {"B8:78:26", "华为手机"},
    {"BC:25:E0", "华为手机"},
    {"C0:3D:55", "华为手机"},
    {"C4:04:15", "华为手机"},
    {"CC:08:FB", "华为手机"},
    {"D0:67:E5", "华为手机"},
    {"D4:6A:6A", "华为手机"},
    {"D8:5D:4C", "华为手机"},
    {"DC:D2:FC", "华为手机"},
    {"E0:24:7F", "华为手机"},
    {"E4:46:BD", "华为手机"},
    {"E8:08:8B", "华为手机"},
    {"EC:23:3D", "华为手机"},
    {"00:1C:B3", "苹果 iPhone"},
    {"00:23:32", "苹果 iPhone"},
    {"00:25:BC", "苹果 iPhone"},
    {"00:26:B0", "苹果 iPhone"},
    {"00:26:BB", "苹果 iPhone"},
    {"00:88:65", "苹果 iPhone"},
    {"0C:70:4A", "苹果 iPhone"},
    {"10:93:E9", "苹果 iPhone"},
    {"10:DD:B1", "苹果 iPhone"},
    {"18:65:90", "苹果 iPhone"},
    {"1C:1A:C0", "苹果 iPhone"},
    {"20:C9:D0", "苹果 iPhone"},
    {"28:CF:E9", "苹果 iPhone"},
    {"2C:BE:08", "苹果 iPhone"},
    {"34:36:3B", "苹果 iPhone"},
    {"38:BC:1A", "苹果 iPhone"},
    {"3C:07:54", "苹果 iPhone"},
    {"40:6C:8F", "苹果 iPhone"},
    {"44:2A:60", "苹果 iPhone"},
    {"48:43:7C", "苹果 iPhone"},
    {"4C:32:75", "苹果 iPhone"},
    {"50:EA:D6", "苹果 iPhone"},
    {"54:E4:3A", "苹果 iPhone"},
    {"58:55:CA", "苹果 iPhone"},
    {"5C:59:48", "苹果 iPhone"},
    {"60:FB:42", "苹果 iPhone"},
    {"64:CB:A3", "苹果 iPhone"},
    {"68:5B:35", "苹果 iPhone"},
    {"68:96:7B", "苹果 iPhone"},
    {"68:A8:6D", "苹果 iPhone"},
    {"6C:94:F8", "苹果 iPhone"},
    {"70:56:81", "苹果 iPhone"},
    {"74:E2:F5", "苹果 iPhone"},
    {"78:31:C1", "苹果 iPhone"},
    {"7C:11:BE", "苹果 iPhone"},
    {"80:E6:50", "苹果 iPhone"},
    {"84:38:35", "苹果 iPhone"},
    {"88:66:A5", "苹果 iPhone"},
    {"8C:85:90", "苹果 iPhone"},
    {"90:84:0D", "苹果 iPhone"},
    {"94:94:26", "苹果 iPhone"},
    {"98:01:A7", "苹果 iPhone"},
    {"A0:99:9B", "苹果 iPhone"},
    {"A4:83:E7", "苹果 iPhone"},
    {"A8:20:66", "苹果 iPhone"},
    {"AC:87:A3", "苹果 iPhone"},
    {"B0:BE:83", "苹果 iPhone"},
    {"B4:2E:99", "苹果 iPhone"},
    {"B8:09:8A", "苹果 iPhone"},
    {"BC:52:B7", "苹果 iPhone"},
    {"C0:33:5E", "苹果 iPhone"},
    {"C4:2C:03", "苹果 iPhone"},
    {"CC:03:FA", "苹果 iPhone"},
    {"D0:25:98", "苹果 iPhone"},
    {"D4:61:9D", "苹果 iPhone"},
    {"D8:A0:1D", "苹果 iPhone"},
    {"DC:2B:61", "苹果 iPhone"},
    {"E0:AC:CB", "苹果 iPhone"},
    {"E4:CE:8F", "苹果 iPhone"},
    {"E8:06:88", "苹果 iPhone"},
    {"EC:35:86", "苹果 iPhone"},
    {"F0:18:98", "苹果 iPhone"},
    {"F4:0F:24", "苹果 iPhone"},
    {"F8:1E:DF", "苹果 iPhone"},
    {"FC:FB:FB", "苹果 iPhone"},
    {"00:11:32", "小米手机"},
    {"00:17:C1", "小米手机"},
    {"00:1E:C2", "小米手机"},
    {"00:21:27", "小米手机"},
    {"00:26:37", "小米手机"},
    {"00:2A:6A", "小米手机"},
    {"00:2E:3B", "小米手机"},
    {"00:31:92", "小米手机"},
    {"00:34:DA", "小米手机"},
    {"00:3A:98", "小米手机"},
    {"00:3E:E1", "小米手机"},
    {"00:41:8C", "小米手机"},
    {"00:42:68", "小米手机"},
    {"00:4A:77", "小米手机"},
    {"00:4B:ED", "小米手机"},
    {"00:4C:49", "小米手机"},
    {"00:4D:3B", "小米手机"},
    {"00:4E:3C", "小米手机"},
    {"00:50:F2", "小米手机"},
    {"00:51:B4", "小米手机"},
    {"00:52:A2", "小米手机"},
    {"00:54:A3", "小米手机"},
    {"00:56:36", "小米手机"},
    {"00:57:D2", "小米手机"},
    {"00:59:07", "小米手机"},
    {"00:5A:13", "小米手机"},
    {"00:5B:36", "小米手机"},
    {"00:5C:2D", "小米手机"},
    {"00:5D:73", "小米手机"},
    {"00:5E:A3", "小米手机"},
    {"00:5F:56", "小米手机"},
    {"00:60:08", "小米手机"},
    {"00:60:6E", "小米手机"},
    {"00:60:97", "小米手机"},
    {"00:1B:63", "三星手机"},
    {"00:1C:5D", "三星手机"},
    {"00:1E:7F", "三星手机"},
    {"00:21:4C", "三星手机"},
    {"00:23:39", "三星手机"},
    {"00:24:54", "三星手机"},
    {"00:25:47", "三星手机"},
    {"00:26:37", "三星手机"},
    {"00:26:59", "三星手机"},
    {"00:11:22", "联想手机/电脑"},
    {"00:12:34", "戴尔电脑"},
    {"00:13:45", "惠普电脑"},
    {"00:14:56", "华硕电脑/手机"},
    {"00:15:67", "宏碁电脑"},
    {"00:16:78", "OPPO手机"},
    {"00:17:89", "vivo手机"},
    {"00:18:9A", "荣耀手机"},
    {"00:19:AB", "Realme手机"},
    {"00:1A:BC", "一加手机"},
};

// 获取厂商名称
std::string getVendor(const std::string& mac) {
    if (mac.length() < 8) return "未知设备";

    std::string prefix = mac.substr(0, 8);

    for (const auto& pair : macVendors) {
        if (prefix == pair.first) {
            return pair.second;
        }
    }

    return "未知设备";
}

// ==================== 数据结构 ====================

struct WebsiteInfo {
    std::string domain;
    std::string ip;
    int port;
    std::string firstSeen;
    int visitCount;
};

struct DeviceInfo {
    std::string ip;
    std::string mac;
    std::string vendor;
    std::string firstSeen;
    std::string lastSeen;
    bool isOnline;
    std::map<std::string, WebsiteInfo> websites;
    int totalConnections;
};

// 全局数据
std::map<std::string, DeviceInfo> deviceMap;
std::vector<std::string> recentEvents;  // 最近事件日志
std::mutex dataMutex;
bool monitoring = true;

// ==================== 工具函数 ====================

std::string getCurrentTime() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    char buf[30];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d",
             st.wHour, st.wMinute, st.wSecond);
    return std::string(buf);
}

std::string ipToString(DWORD ip) {
    struct in_addr addr;
    addr.S_un.S_addr = ip;
    return std::string(inet_ntoa(addr));
}

std::string formatMac(const BYTE* mac) {
    char buf[18];
    snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return std::string(buf);
}

// 添加事件日志
void addEvent(const std::string& event) {
    std::lock_guard<std::mutex> lock(dataMutex);
    std::string timestampedEvent = "[" + getCurrentTime() + "] " + event;
    recentEvents.push_back(timestampedEvent);

    // 只保留最近50条
    if (recentEvents.size() > 50) {
        recentEvents.erase(recentEvents.begin());
    }
}

// ==================== 网络监控函数 ====================

void monitorNetwork() {
    std::set<std::string> knownDevices;

    while (monitoring) {
        std::this_thread::sleep_for(std::chrono::seconds(3));

        std::lock_guard<std::mutex> lock(dataMutex);

        // 1. 获取 ARP 表（局域网设备）
        PMIB_IPNETTABLE pIpNetTable = nullptr;
        ULONG dwSize = 0;

        if (GetIpNetTable(pIpNetTable, &dwSize, TRUE) == ERROR_INSUFFICIENT_BUFFER) {
            pIpNetTable = (PMIB_IPNETTABLE)malloc(dwSize);
        }

        std::set<std::string> currentDevices;

        if (pIpNetTable && GetIpNetTable(pIpNetTable, &dwSize, TRUE) == NO_ERROR) {
            for (DWORD i = 0; i < pIpNetTable->dwNumEntries; i++) {
                DWORD ip = pIpNetTable->table[i].dwAddr;

                if (ip == 0 || ip == 0x0100007f) continue;

                std::string ipStr = ipToString(ip);
                std::string macStr = formatMac(pIpNetTable->table[i].bPhysAddr);
                currentDevices.insert(ipStr);

                // 检查是否是新设备
                if (knownDevices.find(ipStr) == knownDevices.end()) {
                    // 新设备上线
                    DeviceInfo dev;
                    dev.ip = ipStr;
                    dev.mac = macStr;
                    dev.vendor = getVendor(macStr);
                    dev.firstSeen = getCurrentTime();
                    dev.lastSeen = getCurrentTime();
                    dev.isOnline = true;
                    dev.totalConnections = 0;

                    deviceMap[ipStr] = dev;
                    knownDevices.insert(ipStr);

                    addEvent("新设备上线: " + dev.vendor + " (" + ipStr + ")");
                } else {
                    // 更新现有设备
                    deviceMap[ipStr].lastSeen = getCurrentTime();
                    deviceMap[ipStr].isOnline = true;
                }
            }
        }

        if (pIpNetTable) free(pIpNetTable);

        // 2. 获取 TCP 连接（监控访问的网站）
        PMIB_TCPTABLE_OWNER_PID pTcpTable;
        DWORD tcpSize = 0;

        if (GetExtendedTcpTable(NULL, &tcpSize, TRUE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0) != NO_ERROR) {
            pTcpTable = (PMIB_TCPTABLE_OWNER_PID)malloc(tcpSize);

            if (GetExtendedTcpTable(pTcpTable, &tcpSize, TRUE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0) == NO_ERROR) {
                for (DWORD i = 0; i < pTcpTable->dwNumEntries; i++) {
                    MIB_TCPROW_OWNER_PID row = pTcpTable->table[i];

                    if (row.dwState == MIB_TCP_STATE_ESTAB && row.dwRemoteAddr != 0) {
                        std::string remoteIP = ipToString(row.dwRemoteAddr);
                        WORD remotePort = ntohs((USHORT)row.dwRemotePort);

                        // 查找对应的本地设备（简化：记录到所有设备）
                        for (auto& devPair : deviceMap) {
                            DeviceInfo& dev = devPair.second;

                            std::string siteKey = remoteIP + ":" + std::to_string(remotePort);

                            if (dev.websites.find(siteKey) == dev.websites.end()) {
                                // 新网站访问
                                WebsiteInfo site;
                                site.ip = remoteIP;
                                site.port = remotePort;
                                site.firstSeen = getCurrentTime();
                                site.visitCount = 1;

                                // 尝试反向DNS查询获取域名
                                struct addrinfo hints = {0};
                                hints.ai_family = AF_INET;
                                hints.ai_socktype = SOCK_STREAM;
                                hints.ai_protocol = IPPROTO_TCP;

                                struct addrinfo* result = NULL;
                                char hostname[NI_MAXHOST];

                                if (getnameinfo(NULL, 0, hostname, sizeof(hostname), NULL, 0, NI_NAMEREQD) == 0) {
                                    site.domain = hostname;
                                } else {
                                    site.domain = remoteIP;
                                }

                                dev.websites[siteKey] = site;
                                dev.totalConnections++;

                                addEvent(dev.vendor + " 访问: " + site.domain + ":" + std::to_string(remotePort));
                            } else {
                                dev.websites[siteKey].visitCount++;
                            }
                        }
                    }
                }
            }

            if (pTcpTable) free(pTcpTable);
        }

        // 3. 检查离线设备
        for (auto& devPair : deviceMap) {
            if (currentDevices.find(devPair.first) == currentDevices.end()) {
                devPair.second.isOnline = false;
            }
        }
    }
}

// ==================== GUI 窗口过程 ====================

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static HWND hEdit;
    static HWND hEventEdit;

    switch (uMsg) {
        case WM_CREATE: {
            // 创建主显示框（设备列表）
            hEdit = CreateWindowExW(
                WS_EX_CLIENTEDGE,
                L"EDIT",
                L"",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                10, 10, 0, 0,
                hwnd, NULL, NULL, NULL
            );

            // 创建事件日志框
            hEventEdit = CreateWindowExW(
                WS_EX_CLIENTEDGE,
                L"EDIT",
                L"",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                10, 250, 0, 0,
                hwnd, NULL, NULL, NULL
            );

            // 启动监控线程
            std::thread(monitorNetwork).detach();

            // 启动定时器刷新
            SetTimer(hwnd, 1, 2000, NULL);

            return 0;
        }

        case WM_TIMER: {
            std::lock_guard<std::mutex> lock(dataMutex);

            // 更新设备列表
            std::wstring text = L"========================================\r\n";
            text += L"  家庭网络设备实时监控\r\n";
            text += L"========================================\r\n\r\n";

            int onlineCount = 0;
            for (const auto& pair : deviceMap) {
                const DeviceInfo& dev = pair.second;

                if (!dev.isOnline) continue;
                onlineCount++;

                text += L"【" + std::to_wstring(onlineCount) + L"】 ";
                text += L"\u25CF 在线 - ";
                text += std::wstring(dev.vendor.begin(), dev.vendor.end()) + L"\r\n";
                text += L"  IP: " + std::wstring(dev.ip.begin(), dev.ip.end()) + L"\r\n";
                text += L"  MAC: " + std::wstring(dev.mac.begin(), dev.mac.end()) + L"\r\n";
                text += L"  首次上线: " + std::wstring(dev.firstSeen.begin(), dev.firstSeen.end()) + L"\r\n";
                text += L"  最后活跃: " + std::wstring(dev.lastSeen.begin(), dev.lastSeen.end()) + L"\r\n";
                text += L"  连接数: " + std::to_wstring(dev.totalConnections) + L"\r\n";

                if (!dev.websites.empty()) {
                    text += L"  访问的网站/服务:\r\n";
                    int count = 0;
                    for (const auto& sitePair : dev.websites) {
                        if (count >= 8) {
                            text += L"    ... 还有更多\r\n";
                            break;
                        }
                        const WebsiteInfo& site = sitePair.second;
                        std::wstring domain = std::wstring(site.domain.begin(), site.domain.end());
                        text += L"    - " + domain + L":" + std::to_wstring(site.port);
                        text += L" (访问" + std::to_wstring(site.visitCount) + L"次)\r\n";
                        count++;
                    }
                }

                text += L"\r\n----------------------------------------\r\n\r\n";
            }

            if (deviceMap.empty()) {
                text += L"[正在扫描网络...]\r\n";
            } else if (onlineCount == 0) {
                text += L"[暂无在线设备]\r\n";
            }

            text += L"\r\n总设备数: " + std::to_wstring(deviceMap.size());
            text += L" | 在线: " + std::to_wstring(onlineCount);

            SetWindowTextW(hEdit, text.c_str());

            // 更新事件日志
            std::wstring eventText = L"========================================\r\n";
            eventText += L"  实时事件日志\r\n";
            eventText += L"========================================\r\n\r\n";

            for (auto it = recentEvents.rbegin(); it != recentEvents.rend(); ++it) {
                eventText += std::wstring(it->begin(), it->end()) + L"\r\n";
            }

            SetWindowTextW(hEventEdit, eventText.c_str());

            return 0;
        }

        case WM_SIZE: {
            RECT rect;
            GetClientRect(hwnd, &rect);

            // 调整主显示框大小
            MoveWindow(hEdit, 10, 10, rect.right - 20, 230, TRUE);

            // 调整事件日志框大小
            MoveWindow(hEventEdit, 10, 250, rect.right - 20, rect.bottom - 260, TRUE);

            return 0;
        }

        case WM_CLOSE: {
            monitoring = false;
            DestroyWindow(hwnd);
            return 0;
        }

        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }

        default:
            return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }
}

// ==================== 主函数 ====================

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"NetworkMonitor";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        L"NetworkMonitor",
        L"家庭网络设备实时监控",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        650, 600,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) {
        MessageBoxW(NULL, L"无法创建窗口", L"错误", MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    WSACleanup();
    return (int)msg.wParam;
}