#pragma once
#include <windows.h>

#define OBF(s) ObfDecrypt(ObfEncrypt(s))

const char* ObfEncrypt(const char* s);
const char* ObfDecrypt(const char* s);

void PatchETW();
void PatchAMSI();
bool CheckProcesses();
