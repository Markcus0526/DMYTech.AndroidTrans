#pragma once

// CDriverInstallerWrapper command target
typedef char* (*InstallMain_t) (HWND);

class CDriverInstallerWrapper
{
public:
	static HMODULE m_hDll;

	static InstallMain_t m_pInstallMain;

public:
	// Try to load the DriverInstaller.dll
	// returns 
	//     0 success: all symbols were loaded
	//     1 fail: library was not found
	//     2 fail: some symbols are NULL
	static int loadDriverInstaller();
	static void freeDriverInstaller();

public:
	static void installMain (HWND);
};


