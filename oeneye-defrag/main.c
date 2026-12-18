#include <windows.h>
#define COLS 48
#define ROWS 16
#define N (COLS*ROWS)
#define CELL 18
#define IDB_ANALYZE 101
#define IDB_DEFRAG 102
#define IDB_RESET 103
#define IDT_STEP 1
static unsigned char g[N];
static int running = 0, analyzed = 0;
static char status[160] = "Ready. Click Analyze to scan the cluster map.";
static unsigned seed = 12345;
static unsigned rnd(void){ seed = seed*1103515245u + 12345u; return (seed>>16) & 0x7fff; }
static void reset(void){
  int i; seed = 12345;
  for(i=0;i<N;i++){ unsigned r = rnd()%100; g[i] = r<35 ? 0 : (r<80 ? 1 : 2); }
  analyzed = 0; running = 0;
}
static int fragpct(void){
  int i, last = -1, gaps = 0;
  for(i=0;i<N;i++) if(g[i]) last = i;
  if(last < 0) return 0;
  for(i=0;i<last;i++) if(!g[i]) gaps++;
  return gaps*100/(last+1);
}
static int step(void){
  int k, i;
  for(k=0;k<6;k++){
    int f=-1, u=-1;
    for(i=0;i<N;i++) if(!g[i]){ f=i; break; }
    for(i=N-1;i>=0;i--) if(g[i]){ u=i; break; }
    if(f<0 || u<0 || f>u) return 0;
    g[f] = 3; g[u] = 0;
  }
  return 1;
}
static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l){
  switch(m){
  case WM_CREATE: {
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HINSTANCE hi = GetModuleHandleA(NULL);
    HWND b;
    b = CreateWindowA("BUTTON","Analyze",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,20,20,110,30,h,(HMENU)IDB_ANALYZE,hi,NULL);
    SendMessageA(b,WM_SETFONT,(WPARAM)f,TRUE);
    b = CreateWindowA("BUTTON","Defragment",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,140,20,110,30,h,(HMENU)IDB_DEFRAG,hi,NULL);
    SendMessageA(b,WM_SETFONT,(WPARAM)f,TRUE);
    b = CreateWindowA("BUTTON","Reset",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,260,20,110,30,h,(HMENU)IDB_RESET,hi,NULL);
    SendMessageA(b,WM_SETFONT,(WPARAM)f,TRUE);
    reset();
    return 0; }
  case WM_COMMAND:
    switch(LOWORD(w)){
    case IDB_ANALYZE:
      if(!running){ analyzed = 1; wsprintfA(status,"Analyzed: %d%% fragmentation (gaps inside the used region).",fragpct()); }
      break;
    case IDB_DEFRAG:
      if(!analyzed) lstrcpyA(status,"Run Analyze first.");
      else if(!running){ running = 1; SetTimer(h,IDT_STEP,60,NULL); lstrcpyA(status,"Defragmenting (simulation)..."); }
      break;
    case IDB_RESET:
      KillTimer(h,IDT_STEP); reset(); lstrcpyA(status,"Reset. Click Analyze to scan the cluster map.");
      break;
    }
    InvalidateRect(h,NULL,FALSE);
    return 0;
  case WM_TIMER:
    if(!step()){ KillTimer(h,IDT_STEP); running = 0; wsprintfA(status,"Complete. Fragmentation now %d%%.",fragpct()); }
    InvalidateRect(h,NULL,FALSE);
    return 0;
  case WM_ERASEBKGND:
    return 1;
  case WM_PAINT: {
    PAINTSTRUCT ps; HDC dc = BeginPaint(h,&ps);
    RECT rc; int i; HBRUSH br[5], bg;
    char line[200];
    HDC md; HBITMAP bm; HGDIOBJ old, oldf;
    GetClientRect(h,&rc);
    md = CreateCompatibleDC(dc);
    bm = CreateCompatibleBitmap(dc,rc.right,rc.bottom);
    old = SelectObject(md,bm);
    bg = CreateSolidBrush(RGB(15,23,42)); FillRect(md,&rc,bg); DeleteObject(bg);
    br[0] = CreateSolidBrush(RGB(30,41,59));
    br[1] = CreateSolidBrush(RGB(56,189,248));
    br[2] = CreateSolidBrush(RGB(251,146,60));
    br[3] = CreateSolidBrush(RGB(74,222,128));
    br[4] = CreateSolidBrush(RGB(100,116,139));
    for(i=0;i<N;i++){
      RECT r;
      r.left = 20 + (i%COLS)*CELL; r.top = 70 + (i/COLS)*CELL;
      r.right = r.left + CELL - 2; r.bottom = r.top + CELL - 2;
      FillRect(md,&r, analyzed ? br[g[i]] : (g[i] ? br[4] : br[0]));
    }
    for(i=0;i<5;i++) DeleteObject(br[i]);
    oldf = SelectObject(md,GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(md,TRANSPARENT); SetTextColor(md,RGB(226,232,240));
    lstrcpyA(line,"OENEYEdefrag 2.0.0.1 - cluster map (simulation, no disk access)");
    TextOutA(md,390,28,line,lstrlenA(line));
    TextOutA(md,20,70+ROWS*CELL+10,status,lstrlenA(status));
    lstrcpyA(line,"Blue = used   Orange = fragmented   Green = moved   Dark = free");
    TextOutA(md,20,70+ROWS*CELL+34,line,lstrlenA(line));
    SelectObject(md,oldf);
    BitBlt(dc,0,0,rc.right,rc.bottom,md,0,0,SRCCOPY);
    SelectObject(md,old); DeleteObject(bm); DeleteDC(md);
    EndPaint(h,&ps);
    return 0; }
  case WM_DESTROY:
    PostQuitMessage(0);
    return 0;
  }
  return DefWindowProcA(h,m,w,l);
}
int WINAPI WinMain(HINSTANCE hi, HINSTANCE hp, LPSTR cmd, int show){
  WNDCLASSA wc; HWND w; MSG msg; RECT r = {0,0,904,438};
  DWORD st = WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
  ZeroMemory(&wc,sizeof(wc));
  wc.lpfnWndProc = WndProc; wc.hInstance = hi; wc.lpszClassName = "OeneyeDefragWnd";
  wc.hCursor = LoadCursorA(NULL,(LPCSTR)IDC_ARROW);
  RegisterClassA(&wc);
  AdjustWindowRect(&r,st,FALSE);
  w = CreateWindowA("OeneyeDefragWnd","OENEYEdefrag",st,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,NULL,NULL,hi,NULL);
  ShowWindow(w,show); UpdateWindow(w);
  while(GetMessageA(&msg,NULL,0,0) > 0){ TranslateMessage(&msg); DispatchMessageA(&msg); }
  return (int)msg.wParam;
}
