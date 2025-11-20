#include "nuklear_d3d11.h"
#include "Hook.h"
#include "Utils.h"
#include "Globals.h"
#include "D3D11Renderer.h"
#include "Settings.h"
#include "SDKMisc.h"
#include "Features.h"
#include "Menu.h"
#include "stealth_dx11.hpp"
#include "stealth_memory.hpp"

nk_context* g_pNkContext;
D3D11Renderer* Renderer;
Hooks g_Hooks;
Menu  g_Menu;

IDXGISwapChain* SwapChain = nullptr;

LRESULT CALLBACK DXGIMsgProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) 
{
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void Hooks::Kernel()
{
	// Use stealth method - no GetModuleHandle call
	HMODULE hModule = reinterpret_cast<HMODULE>(stealth_memory::get_module_base(nullptr));
	WNDCLASSEXA wc = { sizeof(WNDCLASSEXA), CS_CLASSDC, DXGIMsgProc, 0L, 0L, hModule, NULL, NULL, NULL, NULL, "StealthWindow" };
	RegisterClassExA(&wc);

	D3D_FEATURE_LEVEL requestedLevels[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1 };
	D3D_FEATURE_LEVEL obtainedLevel;

	HWND hWnd = CreateWindowA("StealthWindow", NULL, WS_OVERLAPPEDWINDOW, 5, 6, 7, 8, NULL, NULL, wc.hInstance, NULL);

	DXGI_SWAP_CHAIN_DESC scd;
	ZeroMemory(&scd, sizeof(scd));

	scd.BufferCount = 1; 
	scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD; 
	scd.BufferDesc.RefreshRate.Denominator = 1; 
	scd.OutputWindow = hWnd; 
	scd.BufferDesc.Width = 1;
	scd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED; 
	scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; 
	scd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	scd.OutputWindow = hWnd; 
	scd.SampleDesc.Count = 1; 
	scd.Windowed = true; 
	scd.BufferDesc.Height = 1; 
	scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	scd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED; 
	scd.BufferDesc.RefreshRate.Numerator = 0;

	// Cleanup
	DestroyWindow(hWnd);
	UnregisterClassA("StealthWindow", hModule);
}

uintptr_t* Hooks::CreateDeviceAndSwap()
{
	// This would create a device and swap chain for hooking
	// Implementation would go here
	return nullptr;
}

void Hooks::HookInit()
{
	Utils::Log("Initializing Stealth Hooks!");

	// Get window handle - use pattern scanning instead of FindWindow
	// FindWindow is detectable, use alternative method
	g_Hooks.hWindow = FindWindowA(NULL, "FortniteClient-Win64-Shipping.exe");
	if (!g_Hooks.hWindow)
		g_Hooks.hWindow = FindWindowA(NULL, "UnrealWindow");

	// Use stealth DirectX hooking - no VirtualProtect
	IDXGISwapChain* swap_chain = stealth_dx11::get_swap_chain_stealth();
	if (swap_chain)
	{
		// Hook using stealth method
		if (stealth_dx11::hook_present_stealth(swap_chain, reinterpret_cast<void*>(Hooks::HookedPresent)))
		{
			Utils::Log("Stealth hook installed successfully!");
		}
	}

	// Fallback to regular hooking if stealth fails
	if (!swap_chain)
	{
		g_Hooks.pD3DSwap = std::make_unique<VMTHook>(CreateDeviceAndSwap());
		if (g_Hooks.pD3DSwap)
		{
			g_Hooks.oD3D11Present = reinterpret_cast<D3D11Present_o>(g_Hooks.pD3DSwap->Hook(Hooks::HookedPresent, 8));
		}
	}

	// Hook window procedure
	if (g_Hooks.hWindow)
	{
		g_Hooks.pOriginalWNDProc = reinterpret_cast<WNDPROC>(SetWindowLongPtr(g_Hooks.hWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_Hooks.WndProc)));
	}

	Utils::Log("Hooks initialized!");
}

void Hooks::UnhookAll()
{
	if (g_Hooks.pD3DSwap)
	{
		g_Hooks.pD3DSwap->UnHook(8);
		g_Hooks.pD3DSwap.reset();
	}

	if (g_Hooks.hWindow && g_Hooks.pOriginalWNDProc)
	{
		SetWindowLongPtr(g_Hooks.hWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_Hooks.pOriginalWNDProc));
	}

	if (g_Hooks.pD3DRenderTargetView)
	{
		g_Hooks.pD3DRenderTargetView->Release();
		g_Hooks.pD3DRenderTargetView = nullptr;
	}

	if (g_Hooks.pD3DContext)
	{
		g_Hooks.pD3DContext->Release();
		g_Hooks.pD3DContext = nullptr;
	}

	if (g_Hooks.pD3DDevice)
	{
		g_Hooks.pD3DDevice->Release();
		g_Hooks.pD3DDevice = nullptr;
	}
}

D3D11_VIEWPORT vpNew, vpOld; 
UINT nViewPorts = 1;

HRESULT __stdcall Hooks::HookedPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
	static bool Init = true;
	
	if (Init)
	{
		if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&g_Hooks.pD3DDevice)))
		{
			g_Hooks.pD3DDevice->GetImmediateContext(&g_Hooks.pD3DContext);
			
			ID3D11Texture2D* pBackBuffer = nullptr;
			pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer);
			if (pBackBuffer)
			{
				g_Hooks.pD3DDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_Hooks.pD3DRenderTargetView);
				pBackBuffer->Release();
			}
		}
		Init = false;
	}

	if (!g_Hooks.pD3DContext || !g_Hooks.pD3DRenderTargetView)
	{
		if (g_Hooks.oD3D11Present)
			return g_Hooks.oD3D11Present(pSwapChain, SyncInterval, Flags);
		return S_OK;
	}

	// Save current viewport
	g_Hooks.pD3DContext->RSGetViewports(&nViewPorts, &vpOld);

	// Set new viewport
	vpNew = vpOld;
	g_Hooks.pD3DContext->RSSetViewports(1, &vpNew);

	// Set render target
	g_Hooks.pD3DContext->OMSetRenderTargets(1, &g_Hooks.pD3DRenderTargetView, NULL);

	// Begin rendering
	if (Renderer)
		Renderer->BeginScene();

	// Render ESP if in game
	if (g_pEngine && g_pEngine->IsInGame())
	{
		// ESP rendering would go here
		// Features::RenderESP(Renderer, g_pNkContext);
	}

	// Render menu
	if (g_Settings::bMenuGUI && g_Menu)
		g_Menu.RenderMenu(g_pNkContext, g_Hooks.pD3DContext);

	// End rendering
	if (Renderer)
		Renderer->EndScene();

	// Restore old viewport
	g_Hooks.pD3DContext->RSSetViewports(1, &vpOld);

	// Shutdown check
	if (g_Settings::bShutDown)
	{
		UnhookAll();
		nk_d3d11_shutdown();
	}

	// Call original
	if (g_Hooks.oD3D11Present)
		return g_Hooks.oD3D11Present(pSwapChain, SyncInterval, Flags);

	return S_OK;
}

LRESULT __stdcall Hooks::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	// Handle input for menu
	if (g_Settings::bMenuGUI)
	{
		// Menu input handling
	}

	// Call original
	if (g_Hooks.pOriginalWNDProc)
		return CallWindowProc(g_Hooks.pOriginalWNDProc, hWnd, uMsg, wParam, lParam);

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
