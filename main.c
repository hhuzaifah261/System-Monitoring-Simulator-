#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <tlhelp32.h>
#include <conio.h>

// Global Variables
float ramUsage = 0.0;
int totalProcesses = 0;
char appsToClose[20][50];
int appCount = 0;

// Function Prototypes
void showMenu();
void monitorSystem();
void analyzeSystem();
void clearScreen();
void optimizeSystem();


int main()
{

    int choice;

    while(1)
    {
        showMenu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
			case 1:
			    monitorSystem();
			    break;
			
			case 2:
			    analyzeSystem();
			    break;
			
			case 3:
			    optimizeSystem();
			    break;
			
			case 4:
			    exit(0);
			    break;
            default:
                printf("\nInvalid Choice!\n");
                system("pause");
        }
    }

    return 0;
}

void showMenu()
{
    system("cls");

    printf("=============================================\n");
    printf("   SELF OPTIMIZING OPERATING SYSTEM\n");
    printf("=============================================\n\n");

	printf("1. Monitor System\n");
	printf("2. Analyze System\n");
	printf("3. Optimization Engine\n");
	printf("4. Exit\n");
}

void monitorSystem()
{
    while(1)
    {
        system("cls");

        appCount = 0;
        totalProcesses = 0;

        MEMORYSTATUSEX mem;
        mem.dwLength = sizeof(mem);

        if(GlobalMemoryStatusEx(&mem))
        {
            ramUsage = mem.dwMemoryLoad;
        }

        HANDLE hProcessSnap;
        PROCESSENTRY32 pe32;

        hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

        if(hProcessSnap != INVALID_HANDLE_VALUE)
        {
            pe32.dwSize = sizeof(PROCESSENTRY32);

            if(Process32First(hProcessSnap, &pe32))
            {
                do
                {
                    totalProcesses++;

                    if(strcmp(pe32.szExeFile, "chrome.exe") == 0)
                    {
                        strcpy(appsToClose[appCount], "Google Chrome");
                        appCount++;
                    }

                    if(strcmp(pe32.szExeFile, "msedge.exe") == 0)
                    {
                        strcpy(appsToClose[appCount], "Microsoft Edge");
                        appCount++;
                    }

                    if(strcmp(pe32.szExeFile, "WhatsApp.exe") == 0 ||
                       strcmp(pe32.szExeFile, "WhatsApp.Root.exe") == 0)
                    {
                        strcpy(appsToClose[appCount], "WhatsApp");
                        appCount++;
                    }

                    if(strcmp(pe32.szExeFile, "devcpp.exe") == 0)
                    {
                        strcpy(appsToClose[appCount], "Dev C++");
                        appCount++;
                    }

                    if(strcmp(pe32.szExeFile, "WindowsTerminal.exe") == 0)
                    {
                        strcpy(appsToClose[appCount], "Windows Terminal");
                        appCount++;
                    }

                } while(Process32Next(hProcessSnap, &pe32));

                CloseHandle(hProcessSnap);
            }
        }

        printf("=========================================\n");
        printf("        SYSTEM MONITORING\n");
        printf("=========================================\n\n");

        printf("RAM Usage          : %.0f%%\n", ramUsage);
        printf("Running Processes  : %d\n", totalProcesses);
        printf("CPU Usage          : Calculating in next version...\n");

        printf("\n=========================================\n");
        printf("Auto Refresh: Every 5 Seconds\n");
        printf("Press Q to return to Main Menu.\n");
		
		int i;
        for(i = 0; i < 50; i++)
        {
            Sleep(100);

            if(_kbhit())
            {
                char ch = _getch();

                if(ch == 'q' || ch == 'Q')
                {
                    return;
                }
            }
        }
    }
}
void analyzeSystem()
{
    system("cls");

    printf("=========================================\n");
    printf("         SYSTEM ANALYSIS\n");
    printf("=========================================\n\n");

    // RAM Analysis
    if(ramUsage >= 80)
        printf("RAM Status       : HIGH\n");
    else if(ramUsage >= 60)
        printf("RAM Status       : MEDIUM\n");
    else
        printf("RAM Status       : NORMAL\n");

    // Process Analysis
    if(totalProcesses >= 200)
        printf("Process Status   : TOO MANY PROCESSES\n");
    else if(totalProcesses >= 150)
        printf("Process Status   : MODERATE\n");
    else
        printf("Process Status   : NORMAL\n");

    printf("\n=========================================\n");
    printf("OPTIMIZATION SUGGESTIONS\n");
    printf("=========================================\n");

    if(ramUsage >= 80)
    {
        printf("- Close unnecessary applications.\n");
        printf("- Close Google Chrome extra tabs.\n");
        printf("- Restart heavy software if needed.\n");
    }

    if(appCount > 0)
	{
	    printf("Recommended applications to close:\n\n");
	
	    int i;
	    for(i = 0; i < appCount; i++)
	    {
	        printf("- %s\n", appsToClose[i]);
	    }
	}
	else
	{
	    printf("- No unnecessary applications detected.\n");
	}

    if(ramUsage < 60 && totalProcesses < 150)
    {
        printf("- System is running normally.\n");
        printf("- No optimization required.\n");
    }

    printf("\n");
    system("pause");
}


void optimizeSystem()
{
    system("cls");

    printf("=========================================\n");
    printf("      SELF OPTIMIZATION ENGINE\n");
    printf("=========================================\n\n");

    if(ramUsage >= 80)
    {
        printf("High RAM usage detected.\n");
        printf("Applying memory optimization...\n");

    }
    else
    {
        printf("RAM usage is already normal.\n");
    }

    if(totalProcesses > 200)
	{
	    printf("Too many background processes detected.\n\n");
	
	    printf("Suggested Optimizations:\n");
	    printf("1. Close unnecessary background applications.\n");
	    printf("2. Disable unnecessary startup programs.\n");
	    printf("3. Restart the system if performance remains slow.\n");
	}
	else
	{
	    printf("Background process count is normal.\n");
	}


    system("pause");
}


