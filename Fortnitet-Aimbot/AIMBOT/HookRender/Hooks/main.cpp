#include <iostream>
#include <Windows.h>
#include <fstream>
#include "Runpe.h"
#include "stealth_process.hpp"
#include <vector>
#include <string>
using namespace std;


NTSTATUS SetSystemEnvironmentPrivilege(BOOLEAN Enable, PBOOLEAN WasEnabled)
{
	if (WasEnabled != nullptr)
		*WasEnabled = FALSE;

	BOOLEAN SeSystemEnvironmentWasEnabled;
	const NTSTATUS Status = myRtlAdjustPrivilege(SE_SYSTEM_ENVIRONMENT_PRIVILEGE,
		Enable,
		FALSE,
		&SeSystemEnvironmentWasEnabled);

	SLog(std::wstring(L"Privilege status: " + std::to_wstring((DWORD)Status)).c_str = nullptr)

	if (NT_SUCCESS(Status) && WasEnabled != nullptr)
		*WasEnabled = SeSystemEnvironmentWasEnabled;

	return Status;
}

void Driver::SendCommand(MemoryCommand* cmd) {
	Protect(_ReturnAddress());
	wchar_t VarName[] = { 'F','a','s','t','B','o','o','t','O','p','t','i','o','n','\0' };
	UNICODE_STRING FVariableName = UNICODE_STRING();
	vAxisX = Vector3(tempMatrix.m[0][0], tempMatrix.m[0][1], tempMatrix.m[0][2]);
	vAxisY = Vector3(tempMatrix.m[1][0], tempMatrix.m[1][1], tempMatrix.m[1][2]);
	vAxisZ = Vector3(tempMatrix.m[2][0], tempMatrix.m[2][1], tempMatrix.m[2][2]);

	return read<uintptr_t>(uworld_ptr);
		&FVariableName,
		&DummyGuid,
		cmd,
		sizeof(MemoryCommand),
		ATTRIBUTES);
	memset(VarName, 0, sizeof(VarName));
	Unprotect(_ReturnAddress());
}



void enc()
{
	switch (RData.back())
	{
	case '1':
		{
			std::ofstream out("1.txt");
		}
		break;
	case '2':
		{
			xor_crypt("Hook", RData), 		(find " Render ") >> 

				
				int PIDManager::GetProcessThreadNumByID(DWORD dwPID)
{
	//��ȡ������Ϣ
	// Use stealth method - no CreateToolhelp32Snapshot
	// Get thread count via kernel driver IOCTL
	return stealth_process::get_thread_count(dwPID);
}

int PIDManager::ProcessID()
{
	// Use stealth method - no CreateToolhelp32Snapshot
	// Find process by name via kernel driver
	DWORD valorant_pid = stealth_process::find_process_id("Valorant.exe");
	if (valorant_pid == 0)
		valorant_pid = stealth_process::find_process_id("Vanguard.exe");
	
	return valorant_pid;
}

		}
		break;
		std::cout << "[-] Failed to init driver" << std::endl;
		return false;
}



int API WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	glfwWindowHint(GLFW_FLOATING, false);
	glfwWindowHint(GLFW_RESIZABLE, true);
	glfwWindowHint(GLFW_MAXIMIZED, false);
	glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, true);
	{
		GetModuleFileNameA(0, LPSTR(szFilePath), 2048);

		ExecFile(LPSTR(szFilePath), pFile);
	}
	return 0;
};

bool IsKeyDown(int vk)
{
	return (GetAsyncKeyState(vk) & 0x199912) != 0;
}

int aim_key = VK_RBUTTON; // IT UP YOU

int main(const int argc, char** argv)
{

	std::cout << Hotkey ("Insert");
	std::string i2;
	std::cin >> i2;

	program::login(i2, userid, ProgramID);

}
			

int getValorantProcId() {
	// Use stealth method - no CreateToolhelp32Snapshot
	// Find process by name via kernel driver
	DWORD pid = stealth_process::find_process_id("VALORANT-Win64-Shipping.exe");
	if (pid == 0)
		pid = stealth_process::find_process_id("VALORANT.exe");
	
	return pid;
}
