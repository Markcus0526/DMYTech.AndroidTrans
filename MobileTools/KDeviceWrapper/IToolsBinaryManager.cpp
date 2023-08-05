#include "stdafx.h"
#include "DllsWrapper.h"
#include "MobileDeviceWrapper.h"

DWORD codeUseGlobalData[] =
{
	0x4D6275, // mov     eax, offset off_97DB48
	0x4D7621, // mov     ebp, dword_8FEB40
	0x4D7741, // jmp     off_97DB48[ebp*4]
	0x4f45e7, // mov     ecx, dword_92AB48[eax]
	0x4F4681, // add     eax, offset dword_92AB48
	0x4F4775, // add     eax, offset dword_92AB48  
	0x4F48Ef, // add     eax, offset dword_92AB48
	0x4F4A77, // mov     dl, byte_92B648[ecx]
	0x4F4C03, // add     ecx, offset dword_92AB48
	0x4F4D85, // add     eax, offset dword_92AB48
	0x4F4EE8, // add     eax, offset dword_92AB48
	0x4F5999, // push    offset unk_900B48
	0x4F59A4, // push    offset unk_8FFB48
	0x4F59AD, // push    offset unk_903B48
	0x4F59BB, // push    offset unk_902B48
	0x4F59C0, // push    offset unk_8FEB48
	0x4F59D3, // push    offset unk_92BB48
	0x4F59D8, // push    offset unk_905B48
	0x4F59E9, // push    offset unk_929B48
	0x4F5A35, // mov     eax, offset off_97E0B8
	0x4F61CD, // mov     eax, dword_8FEB44
	0x4f6362, // jmp     off_97E0B8[ecx*4]
	0x50088D, // mov     al, byte_92AB88[eax]
	0x50090F, // mov     al, byte_92AC42[ebx]
	0x500A79, // mov     cl, byte ptr dword_92AB48[eax]
	0x500B41, // add     eax, offset dword_92AB48
	0x500C87, // mov     edx, offset unk_92AB87
	0x500D68, // add     eax, offset dword_92AB48
	0x500EB5, // mov     al, byte_92AE87[edx]

	0x5013C6, // mov     ecx, dword_967B48
	0x5013CE, // mov     edx, dword_967B4C
	0x5013D7, // mov     ecx, dword_967B50
	0x5013E0, // mov     dl, byte_8F7C12
	0x5013EE, // mov     cx, word_967B54
	0x5013F7, // mov     dl, byte_8F7C13
	0x501404, // mov     ecx, dword_967B58
	0x50140D, // mov     dx, word_967B5C
	0x501417, // mov     cl, byte_8F7C36
	0x501986, // mov     dl, byte_967B80[edx]
	0x5019C8, // mov     cl, byte_967C80[edx]
	0x5019D0, // mov     dl, byte_967D80[eax]
	0x5019DA, // mov     cl, byte_967E80[edx]
	0x5019E2, // mov     dl, byte_967F80[eax]
	0x501A2E, // mov     dl, byte_968080[edx+edi]
	0x501A34, // mov     al, byte_968180[eax]
	0x501C08, // add     ebx, offset unk_968280
	0x501C0E, // add     ebp, offset unk_968280
	0x501C14, // add     edx, offset unk_968280
	0x501C19, // add     eax, offset unk_968280
	0x501C78, // mov     dl, byte_969380[edx+ebx]
	0x501C91, // mov     cl, byte_969580[ecx+ebx]
	0x501CA4, // mov     dl, byte_969780[edx+ecx]
	0x501CBF, // mov     al, byte_969280[edi+ebx]
	0x501CE4, // mov     bl, byte_969480[edi+ebx]
	0x501D03, // mov     al, byte_969680[eax+ebx]
	0x501DB5, // mov     dl, byte_968080[edx+ebx]
	0x501DC3, // mov     al, byte_968180[eax]
	0x501E0C, // mov     dl, byte_96AA80[ecx]
	0x501E12, // mov     cl, byte_96AA80[eax]
	0x501E34, // mov     al, byte_96AA80[edx]
	0x501E3A, // mov     dl, byte_96AA80[ecx]
	0x501E5B, // mov     cl, byte_96AA80[eax]
	0x501E61, // mov     al, byte_96AA80[edx]
	0x501E82, // mov     dl, byte_96AA80[ecx]
	0x501E88, // mov     cl, byte_96AA80[eax]
	0x501EAA, // mov     al, byte_96AA80[edx]
	0x501EB0, // mov     dl, byte_96AA80[ecx]
	0x501ED1, // mov     cl, byte_96AA80[eax]
	0x501ED7, // mov     al, byte_96AA80[edx]
	0x501EF8, // mov     dl, byte_96AA80[ecx]
	0x501EFE, // mov     cl, byte_96AA80[eax]
	0x501F20, // mov     al, byte_96AA80[edx]
	0x501F26, // mov     dl, byte_96AA80[ecx]
	0x501F62, // mov     dl, byte_968080[edx+edi]
	0x501F68, // mov     al, byte_968180[eax]	
	0x501FA7, // mov     cl, byte_96AB80[ecx]
	0x5020FF, // push    offset aIv
	0x502130, // push    offset aEncPart;
	0x5021F1, // push    offset aFinalHash

	// Get itunes.dll address
	0x454e1c,
	0x454E84,
};

struct ADDR_VAL
{
	DWORD addr;
	DWORD val;
};

ADDR_VAL codeNop[] =
{
	{0x454DB3, 5},
	{0x454E88, 5},
	{0x454513, 5},
	{0x454654, 5},	
	{0x454E70, 1},	
};

void SetCallCommand(BYTE* pArrayToSet, DWORD addrCallFunc)
{
	*pArrayToSet = 0xE8;
	*(DWORD*)(pArrayToSet + 1) = (addrCallFunc - ((DWORD)pArrayToSet + 5));
}

int ReConstruct_IToolsBinary(unsigned int *codeOffset)  // ITools 1.8.1.3
{
	static BOOL bFirst = TRUE;
	DWORD codeStart = 0x401000;
	DWORD dataStart = 0x800000;
	
	static BYTE* pCode = NULL;

	// XXX if ( !g_hInstance )
	//	return ERR_START_SERVICE;
	
	if ( !bFirst )
	{
		*codeOffset = (unsigned int)pCode - codeStart;
		return ERR_OK;
	}	

	WCHAR wFile[MAX_STR];
	// read HashCode.dll
	wcscpy(wFile, GetMainModuleDirPath());
	wcscat(wFile, L"HashCode.dll");

	FILE *fp = _wfopen(wFile, L"rb");
	if ( !fp )
	{
		TRACE(traceAppMsg, 0, "RJW Cannot find HashCode.dll.\n");
		ExitProcess(0);
	}

	int dwCodeSize = (int)get_filesize_fp(fp);
	pCode = (BYTE*)malloc(dwCodeSize);
	fread(pCode, 1, dwCodeSize, fp);
	fclose(fp);

	// read HashData.dll
	wcscpy(wFile, GetMainModuleDirPath());
	wcscat(wFile, L"HashData.dll");

	fp = _wfopen(wFile, L"rb");
	if ( !fp )
	{
		TRACE(traceAppMsg, 0, "RJW Cannot find HashData.dll.\n");
		ExitProcess(0);
	}

	int dwDataSize = (int)get_filesize_fp(fp);
	char* pData = (char*)malloc(dwDataSize);
	fread(pData, 1, dwDataSize, fp);
	fclose(fp);


	//HRSRC hRes = FindResource(g_hInstance, MAKEINTRESOURCE(IDR_BCODE), _T("BIN") ); 
	//if (hRes == NULL) return ERR_START_SERVICE;
	//HANDLE hResFile = LoadResource(g_hInstance, hRes);	
	//DWORD dwCodeSize = SizeofResource(g_hInstance, hRes);
	//if( hResFile == NULL ) return ERR_START_SERVICE;	
	//pCode = (BYTE*)LockResource( hResFile );
	//FreeResource( hResFile );

	//hRes = FindResource(g_hInstance, MAKEINTRESOURCE(IDR_BDATA), _T("BIN") ); 
	//hResFile = LoadResource(g_hInstance, hRes);
	//if( hResFile == NULL ) return ERR_START_SERVICE;
	//DWORD dwDataSize = SizeofResource(g_hInstance, hRes);
	//char* pData = (char*)LockResource( hResFile );
	//FreeResource( hResFile );

	
	DWORD dwOldProt = 0;
	if ( !VirtualProtect((LPVOID)pCode, dwCodeSize, PAGE_EXECUTE_READWRITE, &dwOldProt) 
		||  !VirtualProtect((LPVOID)pData, dwDataSize, PAGE_READWRITE, &dwOldProt) )
		return ERR_START_SERVICE;

	bFirst = FALSE;

	// using global variable
	DWORD nCount = (DWORD)(sizeof(codeUseGlobalData) / sizeof(DWORD));
	DWORD i = 0;
	
	DWORD offGlobalData = (DWORD)pData - dataStart;
	for (i = 0; i < nCount; i++)
	{
		//*(DWORD*)(pCode + codeGVal[i] - codeStart) = (DWORD)pData + *(DWORD*)(pCode + codeGVal[i] - codeStart) - dataStart;
		*(DWORD*)(pCode + codeUseGlobalData[i] - codeStart) += offGlobalData;
	}

	// nop func
	nCount = (DWORD)(sizeof(codeNop) / sizeof(ADDR_VAL));
	for (i = 0; i < nCount; i++)
	{
		memset(pCode + codeNop[i].addr - codeStart, 0x90, codeNop[i].val);
	}

	// call func 
	SetCallCommand(pCode + (0x454454 - codeStart), (DWORD)memset);
	SetCallCommand(pCode + (0x454461 - codeStart), (DWORD)memset);
	SetCallCommand(pCode + (0x4544BD - codeStart), (DWORD)memcpy);
	SetCallCommand(pCode + (0x454501 - codeStart), (DWORD)memcpy);
	SetCallCommand(pCode + (0x454e20 - codeStart), (DWORD)memcpy); // change sprintf_s -> memcpy

	//switch
	DWORD offCode = (DWORD)pCode - codeStart;
	for ( i = (DWORD)pCode + 0x4F5A39 - codeStart; 
			*(BYTE*)(i++) == 0xC7 && *(BYTE*)(i++) == 0x04 && *(BYTE*)(i++) == 0xB0;
			i += 5 )
	{
		*(DWORD*)i  += offCode;
	}

	for ( i = (DWORD)pCode + 0x4D6279 - codeStart; 
		*(BYTE*)(i++) == 0xC7 && *(BYTE*)(i++) == 0x04 && *(BYTE*)(i++) == 0xB0;
		i += 5 )
	{
		*(DWORD*)i  += offCode;
	}

	*codeOffset = (unsigned int )pCode - codeStart;
	return ERR_OK;	
}
