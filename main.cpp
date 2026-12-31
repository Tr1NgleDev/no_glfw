#include <4dm.h>

using namespace fdm;

// Initialize the DLLMain
initDLL

static auto startTime = std::chrono::high_resolution_clock::now();

static void _stub()
{
	return;
}
static bool _stubBool()
{
	return false;
}
static int _stubInt1()
{
	return 1;
}
static void* _stubPtr()
{
	return nullptr;
}
static double _getTime()
{
	return std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - startTime).count();
}

#define hookEnable(target, detour, original) { \
	hook((target), (detour), (original)); \
	enableHook((target)); \
}

$execAtLoad
{
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetTime")), _getTime, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwInit")), _stubInt1, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwWindowShouldClose")), _stubBool, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetPrimaryMonitor")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetClipboardString")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetVideoMode")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwSetWindowMonitor")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwSetClipboardString")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetWindowSize")), _stub, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwSetCursor")), _stub, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetWin32Window")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwDestroyCursor")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwCreateStandardCursor")), _stubPtr, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwSetCursorPos")), _stub, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwSetInputMode")), _stub, nullptr);
	hookEnable(reinterpret_cast<void*>((uint64_t)GetProcAddress(GetModuleHandleA("glfw3.dll"), "glfwGetCursorPos")), _stub, nullptr);
}
