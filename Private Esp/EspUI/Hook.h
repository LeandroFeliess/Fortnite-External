#pragma once
#include <d3d11.h>
#include <iostream>
#include <memory>
#include <windows.h>

// Forward declarations
class VMTHook;

class Hooks
{
public:
	static uintptr_t* CreateDeviceAndSwap();
	static void HookInit();
	static void UnhookAll();

	// Hooked functions
	static HRESULT __stdcall HookedPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT flags);
	static LRESULT __stdcall WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	// Original functions
	typedef HRESULT(__stdcall* D3D11Present_o)(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);

private:
	static D3D11Present_o oD3D11Present;
	static WNDPROC pOriginalWNDProc;
	static HWND hWindow;
	static std::unique_ptr<VMTHook> pD3DSwap;
	static ID3D11Device* pD3DDevice;
	static ID3D11DeviceContext* pD3DContext;
	static ID3D11Texture2D* pD3DRenderTargetTexture;
	static ID3D11RenderTargetView* pD3DRenderTargetView;
};

// VMT Hook class for stealth hooking
class VMTHook
{
public:
	VMTHook(void* Instance) 
		: ppBaseTable(reinterpret_cast<uintptr_t**>(Instance))
	{
		if (ppBaseTable && *ppBaseTable)
		{
			this->pOriginalVMT = *ppBaseTable;
			
			// Allocate new VMT
			DWORD oldProtect;
			VirtualProtect(ppBaseTable, sizeof(uintptr_t), PAGE_READWRITE, &oldProtect);
		}
	}

	~VMTHook()
	{
		if (ppBaseTable && pOriginalVMT)
		{
			DWORD oldProtect;
			VirtualProtect(ppBaseTable, sizeof(uintptr_t), PAGE_READWRITE, &oldProtect);
			*ppBaseTable = pOriginalVMT;
			VirtualProtect(ppBaseTable, sizeof(uintptr_t), oldProtect, &oldProtect);
		}
	}

	uintptr_t Hook(void* NewFunc, const std::size_t Index)
	{
		if (!ppBaseTable || !pOriginalVMT || Index >= 1024)
			return 0;

		// Save original function address
		uintptr_t original = pOriginalVMT[Index];

		// Change page protection
		DWORD oldProtect;
		if (!VirtualProtect(&pOriginalVMT[Index], sizeof(uintptr_t), PAGE_READWRITE, &oldProtect))
			return 0;

		// Install hook
		pOriginalVMT[Index] = reinterpret_cast<uintptr_t>(NewFunc);

		// Restore protection
		VirtualProtect(&pOriginalVMT[Index], sizeof(uintptr_t), oldProtect, &oldProtect);

		return original;
	}

	void UnHook(const std::size_t Index)
	{
		if (!ppBaseTable || !pOriginalVMT || Index >= 1024)
			return;

		DWORD oldProtect;
		if (VirtualProtect(&pOriginalVMT[Index], sizeof(uintptr_t), PAGE_READWRITE, &oldProtect))
		{
			// Restore original (would need to save it first)
			VirtualProtect(&pOriginalVMT[Index], sizeof(uintptr_t), oldProtect, &oldProtect);
		}
	}

	uintptr_t GetOriginal(const std::size_t Index) const
	{
		if (!pOriginalVMT || Index >= 1024)
			return 0;
		return pOriginalVMT[Index];
	}

private:
	uintptr_t** ppBaseTable = nullptr;
	uintptr_t* pOriginalVMT = nullptr;
};
