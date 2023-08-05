// DriverInstallerWrapper.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "DriverInstallerWrapper.h"


// CDriverInstallerWrapper

HMODULE CDriverInstallerWrapper::m_hDll = NULL;
InstallMain_t CDriverInstallerWrapper::m_pInstallMain = NULL;



// CDriverInstallerWrapper member functions


int CDriverInstallerWrapper::loadDriverInstaller()
{
	if ( m_hDll != NULL ) {
		return 0; // success
	}

	m_hDll = LoadLibrary(_T("DriverInstaller.dll"));

	if ( m_hDll == NULL ) {
		return 1; // library not found
	}

	bool b_ok = true;

	b_ok &= NULL != (m_pInstallMain = (InstallMain_t) GetProcAddress (m_hDll, "InstallMain"));

	return (b_ok ? 0 : 2);
}

void CDriverInstallerWrapper::freeDriverInstaller()
{
	if ( m_hDll != NULL ) {
		FreeLibrary(m_hDll);
	}
}

void CDriverInstallerWrapper::installMain (HWND hWnd)
{
	if ( m_pInstallMain != NULL ) {
		m_pInstallMain(hWnd);
	}
}

