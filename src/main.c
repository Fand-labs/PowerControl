#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define CMD_TIMEOUT 10000
#define WM_TRAYICON (WM_USER + 1)
#define ID_TRAY 1
#define IDM_MIN 201
#define IDM_MAX 202
#define IDM_EXIT 203

static char origScheme[128] = {0};
static char minScheme[128] = {0};
static char maxScheme[128] = {0};
static int selectedMode = 0;

static int validGuid(const char* g){ if(!g||strlen(g)<36) return 0; return g[8]=='-'&&g[13]=='-'&&g[18]=='-'&&g[23]=='-'; }

static int runCmd(const char* cmd){
    STARTUPINFOA si={sizeof(si)}; PROCESS_INFORMATION pi; char buf[2048];
    snprintf(buf,sizeof(buf),"cmd /c %s >nul 2>&1",cmd);
    if(!CreateProcessA(NULL,buf,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)) return 0;
    DWORD start=GetTickCount();
    for(;;){ if(WaitForSingleObject(pi.hProcess,100)==WAIT_OBJECT_0) break; if(GetTickCount()-start>CMD_TIMEOUT){TerminateProcess(pi.hProcess,1);break;} }
    DWORD code=1; GetExitCodeProcess(pi.hProcess,&code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); return code==0;
}

static void getActiveScheme(char* out,size_t sz){
    char tmp[MAX_PATH]; GetTempPathA(MAX_PATH,tmp); strcat(tmp,"pc_tray.txt");
    char c2[2048]; snprintf(c2,sizeof(c2),"cmd /c powercfg /getactivescheme > \"%s\" 2>&1",tmp);
    STARTUPINFOA si={sizeof(si)}; PROCESS_INFORMATION pi;
    if(CreateProcessA(NULL,c2,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){ WaitForSingleObject(pi.hProcess,CMD_TIMEOUT); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); }
    FILE* f=fopen(tmp,"r");
    char buf[1024]={0};
    if(f){ fread(buf,1,sizeof(buf)-1,f); fclose(f); }
    FILE* _l=fopen("C:\\Users\\Admin\\AppData\\Local\\Temp\\PowerControl_debug.log","a");
    if(_l){ fprintf(_l,"buf=[%s]\n",buf); fflush(_l); fclose(_l);}
    char* g=buf; while(*g){ if(strlen(g)>=36 && g[8]=='-'&&g[13]=='-'&&g[18]=='-'&&g[23]=='-'){ sscanf(g,"%36s",out); break;} g++; }
    DeleteFileA(tmp);
}

static void findSchemeByName(const char* name,char* out){
    char tmp[MAX_PATH]; GetTempPathA(MAX_PATH,tmp); strcat(tmp,"pc_list.txt");
    char cmd[512]; snprintf(cmd,sizeof(cmd),"powercfg /list");
    // capture to file via redirect
    char c2[2048]; snprintf(c2,sizeof(c2),"cmd /c %s > \"%s\" 2>&1",cmd,tmp);
    STARTUPINFOA si={sizeof(si)}; PROCESS_INFORMATION pi;
    if(CreateProcessA(NULL,c2,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){
        WaitForSingleObject(pi.hProcess, CMD_TIMEOUT); CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
    }
    FILE* f=fopen(tmp,"r");
    if(f){ char line[512]; while(fgets(line,sizeof(line),f)){ if(strstr(line,name)){ char* g=line; while(*g){ if(strlen(g)>=36 && g[8]=='-'&&g[13]=='-'&&g[18]=='-'&&g[23]=='-'){ sscanf(g,"%36s",out); break;} g++; } if(out[0]) break; } } fclose(f); }
    DeleteFileA(tmp);
}

static int isOnAC(){ SYSTEM_POWER_STATUS sps; if(!GetSystemPowerStatus(&sps)) return 1; return sps.ACLineStatus==1; }

static int setVal(const char* scheme,const char* setting,int val,int ac){
    char cmd[256]; snprintf(cmd,sizeof(cmd),"powercfg -set%svalueindex %s SUB_PROCESSOR %s %d", ac?"ac":"dc", scheme, setting, val);
    return runCmd(cmd);
}

static int ensureScheme(const char* name,char* guid){
    findSchemeByName(name,guid);
    if(validGuid(guid)) return 1;
    guid[0]=0;
    char tmp[MAX_PATH]; GetTempPathA(MAX_PATH,tmp); strcat(tmp,"pc_dup.txt");
    char c2[2048]; snprintf(c2,sizeof(c2),"cmd /c powercfg -duplicatescheme %s > \"%s\" 2>&1", origScheme, tmp);
    STARTUPINFOA si={sizeof(si)}; PROCESS_INFORMATION pi;
    if(CreateProcessA(NULL,c2,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){ WaitForSingleObject(pi.hProcess,CMD_TIMEOUT); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); }
    FILE* f=fopen(tmp,"r");
    if(f){ char line[512]; while(fgets(line,sizeof(line),f)){ char* g=line; while(*g){ if(strlen(g)>=36 && g[8]=='-'&&g[13]=='-'&&g[18]=='-'&&g[23]=='-'){ sscanf(g,"%36s",guid); break;} g++; } if(guid[0]) break; } fclose(f); }
    DeleteFileA(tmp);
    if(!validGuid(guid)) return 0;
    char cmd[256]; snprintf(cmd,sizeof(cmd),"powercfg -changename %s \"%s\"",guid,name);
    return runCmd(cmd);
}

static int applyMin(){
    if(!validGuid(minScheme)) return 0;
    int ok=1;
    if(isOnAC()){ ok&=setVal(minScheme,"PROCTHROTTLEMAX",1,1); ok&=setVal(minScheme,"PROCTHROTTLEMIN",1,1); }
    else { ok&=setVal(minScheme,"PROCTHROTTLEMAX",1,1); ok&=setVal(minScheme,"PROCTHROTTLEMAX",1,0); ok&=setVal(minScheme,"PROCTHROTTLEMIN",1,1); ok&=setVal(minScheme,"PROCTHROTTLEMIN",1,0); }
    if(!ok) return 0;
    char cmd[256]; snprintf(cmd,sizeof(cmd),"powercfg /setactive %s",minScheme);
    if(!runCmd(cmd)) return 0;
    char cur[128]={0}; getActiveScheme(cur,sizeof(cur));
    return strcmp(cur,minScheme)==0;
}
static int applyMax(){
    if(!validGuid(maxScheme)) return 0;
    int ok=1;
    if(isOnAC()){ ok&=setVal(maxScheme,"PROCTHROTTLEMAX",100,1); }
    else { ok&=setVal(maxScheme,"PROCTHROTTLEMAX",100,1); ok&=setVal(maxScheme,"PROCTHROTTLEMAX",100,0); }
    if(!ok) return 0;
    char cmd[256]; snprintf(cmd,sizeof(cmd),"powercfg /setactive %s",maxScheme);
    if(!runCmd(cmd)) return 0;
    char cur[128]={0}; getActiveScheme(cur,sizeof(cur));
    return strcmp(cur,maxScheme)==0;
}

static void iniPath(char* buf,size_t sz){ GetModuleFileNameA(NULL,buf,sz); char* s=strrchr(buf,'\\'); if(s){*s=0;} strcat(buf,"\\PowerControl.ini"); }
static void saveProfile(const char* p){ char path[MAX_PATH]; iniPath(path,sizeof(path)); WritePrivateProfileStringA("Settings","LastProfile",p,path); }
static void loadProfile(char* out,size_t sz){ char path[MAX_PATH]; iniPath(path,sizeof(path)); GetPrivateProfileStringA("Settings","LastProfile","",out,sz,path); }

static NOTIFYICONDATA nid;
static UINT WM_TASKBARCREATED = 0;
static HMENU hMenu;

static void updateMenuChecks(){
    CheckMenuItem(hMenu, IDM_MIN, MF_BYCOMMAND | (selectedMode==1?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(hMenu, IDM_MAX, MF_BYCOMMAND | (selectedMode==2?MF_CHECKED:MF_UNCHECKED));
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam){
    if(msg==WM_TASKBARCREATED){
    BOOL r=Shell_NotifyIcon(NIM_ADD,&nid);
    Shell_NotifyIcon(NIM_SETVERSION,&nid);
        return 0;
    }
    switch(msg){
        case WM_TRAYICON:
            { FILE* _l=fopen("C:\\Users\\Admin\\AppData\\Local\\Temp\\PowerControl_debug.log","a");
              if(_l){ fprintf(_l,"WM_TRAYICON lParam=%lu\\n",(unsigned long)lParam); fflush(_l); fclose(_l);}
            }
            if(LOWORD(lParam)==WM_RBUTTONUP || LOWORD(lParam)==WM_LBUTTONUP || lParam==WM_RBUTTONUP || lParam==WM_LBUTTONUP){
                FILE* _l=fopen("C:\\Users\\Admin\\AppData\\Local\\Temp\\PowerControl_debug.log","a");
                if(_l){ fprintf(_l,"CLICK lParam=%lu hMenu=%p\\n",(unsigned long)lParam,(void*)hMenu); fflush(_l); }
                POINT pt; GetCursorPos(&pt);
                SetWindowPos(hwnd, HWND_TOPMOST, 0,0,0,0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
                SetForegroundWindow(hwnd);
                updateMenuChecks();
                BOOL tp=TrackPopupMenu(hMenu, TPM_BOTTOMALIGN|TPM_LEFTALIGN, pt.x, pt.y, 0, hwnd, NULL);
                SetWindowPos(hwnd, HWND_NOTOPMOST, 0,0,0,0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
                if(_l){ fprintf(_l,"TrackPopupMenu=%d err=%lu\\n",tp,GetLastError()); fflush(_l); fclose(_l); }
                PostMessage(hwnd, WM_NULL, 0, 0);
            }
            break;
        case WM_COMMAND:
            if(LOWORD(wParam)==IDM_MIN){
                if(applyMin()){ selectedMode=1; saveProfile("MIN"); }
            } else if(LOWORD(wParam)==IDM_MAX){
                if(applyMax()){ selectedMode=2; saveProfile("MAX"); }
            } else if(LOWORD(wParam)==IDM_EXIT){
                if(validGuid(origScheme)){ char cmd[256]; snprintf(cmd,sizeof(cmd),"powercfg /setactive %s",origScheme); runCmd(cmd); }
                Shell_NotifyIcon(NIM_DELETE,&nid);
                DestroyWindow(hwnd);
            }
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }
    return DefWindowProc(hwnd,msg,wParam,lParam);
}

int WINAPI WinMain(HINSTANCE hInst,HINSTANCE hPrev,LPSTR lpCmd,int nShow){
    FILE* _dbg=fopen("C:\\Users\\Admin\\AppData\\Local\\Temp\\PowerControl_debug.log","a");
    if(_dbg){ fprintf(_dbg,"WinMain entry\\n"); fflush(_dbg); }
    HANDLE mutex=CreateMutexA(NULL,TRUE,"Global\\PowerControl_SingleInstance");
    if(_dbg){ fprintf(_dbg,"mutex created err=%lu\\n",GetLastError()); fflush(_dbg); }
    if(_dbg){ fprintf(_dbg,"calling getActiveScheme\\n"); fflush(_dbg); }
    getActiveScheme(origScheme,sizeof(origScheme));
    if(_dbg){ fprintf(_dbg,"origScheme=%s valid=%d\\n",origScheme,validGuid(origScheme)); fflush(_dbg); }
    if(!validGuid(origScheme)){ CloseHandle(mutex); return 1; }
    if(!ensureScheme("PowerControl_MIN",minScheme)){ CloseHandle(mutex); return 1; }
    if(!ensureScheme("PowerControl_MAX",maxScheme)){ CloseHandle(mutex); return 1; }
    char cur[128]={0}; getActiveScheme(cur,sizeof(cur));
    if(validGuid(cur)){ if(strcmp(cur,minScheme)==0) selectedMode=1; else if(strcmp(cur,maxScheme)==0) selectedMode=2; }
    char prof[16]={0}; loadProfile(prof,sizeof(prof));
    if(strcmp(prof,"MIN")==0){ if(applyMin()){ selectedMode=1; saveProfile("MIN"); } else selectedMode=0; }
    else if(strcmp(prof,"MAX")==0){ if(applyMax()){ selectedMode=2; saveProfile("MAX"); } else selectedMode=0; }

    WM_TASKBARCREATED = RegisterWindowMessageA("TaskbarCreated");
    WNDCLASS wc={0};
    wc.lpfnWndProc=WndProc;
    wc.hInstance=hInst;
    wc.lpszClassName="PowerControlTray";
    RegisterClass(&wc);
    HWND hwnd=CreateWindow("PowerControlTray","PowerControl",0,0,0,0,0,NULL,NULL,hInst,NULL);
    if(_dbg){ fprintf(_dbg,"hwnd=%p\\n",(void*)hwnd); fflush(_dbg); }
    if(!hwnd){ if(_dbg)fclose(_dbg); CloseHandle(mutex); return 1; }

    hMenu=CreatePopupMenu();
    AppendMenu(hMenu,MF_STRING,IDM_MIN,"Baixo Consumo");
    AppendMenu(hMenu,MF_STRING,IDM_MAX,"Alto Desempenho");
    AppendMenu(hMenu,MF_SEPARATOR,0,NULL);
    AppendMenu(hMenu,MF_STRING,IDM_EXIT,"Sair");

    memset(&nid,0,sizeof(nid));
    nid.cbSize=sizeof(nid);
    nid.hWnd=hwnd;
    nid.uID=ID_TRAY;
    nid.uFlags=NIF_ICON|NIF_MESSAGE|NIF_TIP;
    nid.uCallbackMessage=WM_TRAYICON;
    nid.hIcon=LoadIcon(hInst, MAKEINTRESOURCE(1));
    if(!nid.hIcon) nid.hIcon=LoadIcon(NULL, IDI_APPLICATION);
    strcpy(nid.szTip,"PowerControl");
    BOOL addRes=Shell_NotifyIcon(NIM_ADD,&nid);
    if(_dbg){ fprintf(_dbg,"NIM_ADD=%d err=%lu\\n",addRes,GetLastError()); fflush(_dbg); }
    nid.uVersion=NOTIFYICON_VERSION_4;
    Shell_NotifyIcon(NIM_SETVERSION,&nid);

    MSG msg;
    while(GetMessage(&msg,NULL,0,0)){ TranslateMessage(&msg); DispatchMessage(&msg); }
    Shell_NotifyIcon(NIM_DELETE,&nid);
    CloseHandle(mutex);
    return 0;
}
