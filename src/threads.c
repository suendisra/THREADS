/**
  @file     threads.c
  @brief    Source file for THREADS application
  @author   suendisra
*/
#include "threads.h"

// static prototypes
static BOOL Start(void);
static void Stop(void);

// static prototypes
static BOOL Logging(const BOOL load);
static BOOL Start(void);
static void Stop(void);

/* wWinMain */
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previnst, LPWSTR cmd, int show)
{
    QUAD    dims = {0};

    if(Logging(TRUE))
    {
        LTRACE(logger, IDS_TRACE_ENTER, L"wWinMain()");

        // create window and loop it
        WinInit(instance, previnst, cmd, show);
        QuadCentered(win.client.mx, win.client.my, win.client.cl, win.client.cl, &dims);
        if(Window(APP_TITLE, dims, NULL, &wnd))
        {
            LDEBUG(logger, IDS_DEBUG_WINDOW_CREATED);
            WindowConfig(Start, NULL, Stop, &wnd);
            WindowFunc(WM_PAINT, (void*)Draw, &wnd);
            WindowFunc(WM_KEYDOWN, (void*)Input, &wnd);
            WindowFunc(WM_KEYUP, (void*)Input, &wnd);
            WindowFunc(WM_TIMER, (void*)ThreadCheck, &wnd);
            WindowIcon(IDI_THREADS, &wnd);
            Loop(wnd);
        }

        LTRACE(logger, IDS_TRACE_EXIT, L"wWinMain()");
        Logging(FALSE);
    }

    return(0);
}

/* stand up or tear down logging for the application */
static BOOL Logging(const BOOL load)
{
    wchar_t path[STR_PATH] = {0};
    BOOL    success = FALSE;

    if(load)
    {
        // identify the path to log all application textual logs
        if(FolderApp(path, sizeof(path), L"%s", APP_LOG))
        {
            // create the logging object
            if(Log(path, &logger))
            {
                // pass the logging object to all DLLs which need it
                UtilLogger(logger);
                GphLogger(logger);
                WinLogger(logger);
                success = TRUE;
            }
        }
    }else{
        // stop the logging process and perform cleanup
        success = LogKill(&logger);
    }

    return(success);
}

/* start application */
static BOOL Start(void)
{
    BOOL    success = FALSE;

    LTRACE(logger, IDS_TRACE_ENTER, L"Start()");

    // set in the application defaults
    Defaults();

    // load and set window icon
    TextSet(wnd.handl, 0, L"%s - %s", APP_TITLE, APP_VERSION);
    if(Logic(TRUE))
    {
        success = Graphics(TRUE);
        if(!success)
        {
            LCRIT(logger, IDS_CRIT_GRAPHICS_FAILED);
        }
    }else{
        LCRIT(logger, IDS_CRIT_LOGIC_FAILED);
    }

    LTRACE(logger, IDS_TRACE_ENTER, L"Start()");
    return(success);
}

/* stop application */
static void Stop(void)
{
    LTRACE(logger, IDS_TRACE_ENTER, L"Stop()");

    Logic(FALSE);
    Graphics(FALSE);
    WindowKill(&wnd);

    LTRACE(logger, IDS_TRACE_EXIT, L"Stop()");
}
