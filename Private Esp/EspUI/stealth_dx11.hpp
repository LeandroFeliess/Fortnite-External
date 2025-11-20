#pragma once
#include <d3d11.h>
#include <dxgi.h>

// Stealth DirectX 11 hooking - no detectable VirtualProtect
namespace stealth_dx11
{
	// Get swap chain without detectable APIs
	IDXGISwapChain* get_swap_chain_stealth();
	
	// Hook Present without VirtualProtect
	bool hook_present_stealth(IDXGISwapChain* swap_chain, void* hook_function);
	
	// Unhook Present stealthily
	bool unhook_present_stealth(IDXGISwapChain* swap_chain);
	
	// Get device context stealthily
	ID3D11DeviceContext* get_device_context_stealth(IDXGISwapChain* swap_chain);
	
	// Initialize stealth hooks
	bool initialize_stealth_hooks();
	
	// Cleanup stealth hooks
	void cleanup_stealth_hooks();
}

