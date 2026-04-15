#include <windows.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 100
#define MAX_TRIES 6
#define MAX_LEVELS 61


#define IDC_INPUT_BOX  101
#define IDC_GUESS_BTN  102
#define IDC_NEW_BTN    103
#define IDC_EXIT_BTN   104


typedef struct { const char *word; const char *hint; } Entry;
static const Entry entries[MAX_LEVELS] = {
    {"Digital content","Text, images, audio, and video that exists in a digital format."},
    {"Personal devices","Where digital content can be accessed, alongside professional software and open platforms."},
    {"Audience","A key factor to consider when creating and sharing digital content."},
    {"Word processing","Software used to create resumes, portfolios, and other professional materials."},
    {"Video editing","Software used to promote your content to your target audience."},
    {"Topic","The first step in creating and sharing high-quality digital content."},
    {"Format","Possible forms of digital content such as text, image, audio, and video."},
    {"Purpose","Digital content is created to inform, educate, or entertain."},
    {"Sharing","Important for reaching a wider audience with your digital message."},
    {"High quality","Digital content should be well-written, well-researched, and well-edited."},
    {"Cross-platform integration","Helps reach a wider audience and better engagement."},
    {"Universal formats","One tip for implementing cross-platform integration."},
    {"Cloud storage","Used to store digital content for access from any device."},
    {"Scheduling tools","Help to publish content across multiple platforms simultaneously."},
    {"Key Performance Indicator","Metrics like traffic, engagement, and leads to measure content success."},
    {"Analytics tools","Used to track KPIs and understand content performance."},
    {"A/B testing","Testing different versions of content to see which performs better."},
    {"Brand awareness","A potential KPI that can be tricky in assessment questions."},
    {"Presentation software","Tool used alongside word processing and video editing for content creation."},
    {"Search Engine Optimization","Important best practice when improving digital content."},
    {"Innovation","Creating content that is new, creative, and stands out."},
    {"Originality","Putting your own spin on ideas to differentiate your content."},
    {"Creative Suite","Includes Photoshop, Illustrator, and other tools for content creation."},
    {"Microsoft Office","Suite including Word, Excel, PowerPoint, and more."},
    {"Google Workspace","Cloud-based suite with Docs, Sheets, and Slides."},
    {"Cross-platform optimization","Ensures content looks good on all devices."},
    {"Responsive design","Adapts digital content to different screen sizes."},
    {"Optimize images","Key step when preparing content for different platforms."},
    {"Risk","Not optimizing for platforms can damage brand reputation."},
    {"Accessibility","Benefit of using universal content formats for broader reach."},
    {"Data Visualization","The graphical representation of information and data using visual elements like charts, graphs, and maps."},
    {"Insight","A deep understanding of a complex data set gained through visualization or analysis."},
    {"Visualization Tools","Software applications used to represent data graphically, such as Excel, Google Charts, or Tableau."},
    {"Data Manipulation","The process of changing data to make it easier to read or analyze, including cleaning and transforming."},
    {"Data Transformation","The process of converting data into a desired format or structure."},
    {"Data Ethics","The branch of ethics that studies moral problems related to data collection, usage, and sharing."},
    {"Consent","Permission given by individuals for the collection and use of their data, a key ethical principle."},
    {"Data Attribution","The act of acknowledging the original source of a dataset used in analysis or visualization."},
    {"Data Accuracy","The degree to which data correctly reflects the real-world object or event it describes."},
    {"Ethical Visualization","The practice of presenting data in a fair, honest, and non-deceptive way."},
    {"Visualization","A graphical representation of data, which is not itself a manipulation technique."},
    {"Data Cleaning","The process of detecting and correcting corrupt, inaccurate, or incomplete data."},
    {"Effectiveness","A measure of how well a data technique achieves its goal, though not always linked to transparency."},
    {"Dataset Selection","The process of choosing the right dataset to begin analysis."},
    {"Error Correction","A key part of cleaning, involving the identification and fixing of mistakes in data."},
    {"Data Filtering","A technique that displays only the data that meets specified criteria."},
    {"Data Aggregation","The process of combining multiple data points into a single summary value or group."},
    {"Transparency","Clear documentation of methods used in data analysis, allowing reproducibility."},
    {"Grouping","The act of combining similar data into categories, often as part of aggregation."},
    {"Complex Dataset","A dataset with multiple variables, relationships, or formats, requiring visualization."},
    {"Data Wrangling","The process of cleaning, restructuring, and enriching raw data into a usable format."},
    {"Merging","Combining data from different sources into one comprehensive dataset."},
    {"Data Mapping","Matching fields from one data source to another to unify or transform data."},
    {"Source Identification","Recognizing and recording where data originally came from."},
    {"Credible Source","A trustworthy, transparent, and well-documented origin of data."},
    {"Interactive Visualization","A data display that allows users to engage with data in real time through clicks, filters, etc."},
    {"Error Identification","The process of finding inconsistencies or mistakes in a dataset."},
    {"Data Analysis","The process of examining, organizing, and interpreting data to extract insights."},
    {"Data Munging","The process of manually converting or mapping data from one raw form into another for analysis."},
    {"Format Transformation","Altering the format of data, such as converting text to numbers or merging columns."},
    {"Data Publication","The act of sharing data or visualizations in reports, articles, or online platforms."}
};


static HWND hLevelLabel, hHintLabel, hWordLabel, hInputBox, hGuessBtn;
static HWND hStatusLabel, hUsedLabel, hHangmanLabel, hNewGameBtn, hExitBtn;

static char secret[MAX_WORD_LENGTH];
static char guessedLetters[26];
static int guessedCount, tries, currentLevel, levelOrder[MAX_LEVELS];

static void updateDisplay() {
    char display[2*MAX_WORD_LENGTH+1] = {0};
    for (int i = 0; secret[i]; ++i) {
        if (secret[i] == ' ') {
            display[2*i] = ' ';
        } else {
            bool found = false;
            for (int j = 0; j < guessedCount; ++j) {
                if (tolower(guessedLetters[j]) == tolower(secret[i])) {
                    found = true; break;
                }
            }
            display[2*i] = found ? secret[i] : '_';
        }
        display[2*i+1] = ' ';
    }
    SetWindowText(hWordLabel, display);

    char used[200] = "Litere folosite: ";
    for (int i = 0; i < guessedCount; ++i) {
        char tmp[3] = { guessedLetters[i], ' ', 0 };
        strncat(used, tmp, sizeof(used)-strlen(used)-1);
    }
    SetWindowText(hUsedLabel, used);

    static const char *art[MAX_TRIES+1] = {
        "  -------\n","  |/    |\n","  |     O\n","  |    /|\\\n","  |    / \\\n","  |\n","_|__\n"
    };
    char hangman[200] = {0};
    for (int i = 0; i <= tries && i <= MAX_TRIES; ++i) strcat(hangman, art[i]);
    SetWindowText(hHangmanLabel, hangman);
}

static void StartLevel(HWND hwnd) {
    tries = guessedCount = 0;
    EnableWindow(hGuessBtn, TRUE);
    EnableWindow(hInputBox, TRUE);
    ShowWindow(hNewGameBtn, SW_HIDE);
    ShowWindow(hExitBtn, SW_HIDE);

    if (currentLevel >= MAX_LEVELS) {
        SetWindowText(hStatusLabel, "Ai terminat toate cuvintele!");
        EnableWindow(hGuessBtn, FALSE);
        EnableWindow(hInputBox, FALSE);
        ShowWindow(hNewGameBtn, SW_SHOW);
        ShowWindow(hExitBtn, SW_SHOW);
        return;
    }

    int randomIndex = levelOrder[currentLevel];

    char lvl[32];
    sprintf(lvl, "Nivel %d/%d", currentLevel + 1, MAX_LEVELS);
    SetWindowText(hLevelLabel, lvl);
    SetWindowText(hHintLabel, entries[randomIndex].hint);
    strcpy(secret, entries[randomIndex].word);

    SetWindowText(hStatusLabel, "Ghiceste cuvantul!");
    updateDisplay();
}




static void ResetAll(HWND hwnd) {
    currentLevel = 0;
    for (int i = 0; i < MAX_LEVELS; ++i) levelOrder[i] = i;


    srand((unsigned)time(NULL));
    for (int i = MAX_LEVELS - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int t = levelOrder[i];
        levelOrder[i] = levelOrder[j];
        levelOrder[j] = t;
    }

    StartLevel(hwnd);
}


static void OnGuess(HWND hwnd) {
    char buf[4] = {0};
    GetWindowText(hInputBox, buf, sizeof(buf));
    SetWindowText(hInputBox, "");

    char g = tolower(buf[0]);
    if (!isalnum(g) && g != '/' && g != '-' && g != '_') return;

    for (int i = 0; i < guessedCount; ++i) {
        if (guessedLetters[i] == g) return;
    }

    guessedLetters[guessedCount++] = g;

    bool match = false;
    for (int i = 0; secret[i]; ++i) {
        if (tolower(secret[i]) == g) {
            match = true;
        }
    }

    if (!match) ++tries;

    SetWindowText(hStatusLabel, match ? "Caracter corect!" : "Caracter gresit!");
    updateDisplay();


    bool complete = true;
    for (int i = 0; secret[i]; ++i) {
        if (secret[i] == ' ') continue;
        bool found = false;
        for (int j = 0; j < guessedCount; ++j) {
            if (tolower(secret[i]) == guessedLetters[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            complete = false;
            break;
        }
    }

    if (complete) {
        MessageBox(hwnd, "Nivel completat!", "Felicitari!", MB_OK);
        currentLevel++;
        if (currentLevel < MAX_LEVELS) {
            StartLevel(hwnd);
        } else {
            SetWindowText(hStatusLabel, "Ai castigat toate nivelurile!");
            EnableWindow(hGuessBtn, FALSE);
            EnableWindow(hInputBox, FALSE);
            ShowWindow(hNewGameBtn, SW_SHOW);
            ShowWindow(hExitBtn, SW_SHOW);
        }
    } else if (tries >= MAX_TRIES) {
    char msg[200];
    sprintf(msg, "Ai pierdut! Cuvantul era: %s", secret);
    SetWindowText(hStatusLabel, msg);

    EnableWindow(hGuessBtn, FALSE);
    EnableWindow(hInputBox, FALSE);

    // Activăm corect butoanele pentru a permite interacțiunea
    EnableWindow(hNewGameBtn, TRUE);
    EnableWindow(hExitBtn, TRUE);

    ShowWindow(hNewGameBtn, SW_SHOW);
    ShowWindow(hExitBtn, SW_SHOW);
}

}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch(msg) {
    case WM_CREATE: {
        HINSTANCE hInst = ((LPCREATESTRUCT)lParam)->hInstance;
        hLevelLabel   = CreateWindow("STATIC","",WS_CHILD|WS_VISIBLE,20,10,200,20,hwnd,NULL,hInst,NULL);
        CreateWindow("STATIC","Indiciu:",WS_CHILD|WS_VISIBLE,20,30,60,20,hwnd,NULL,hInst,NULL);
        hHintLabel    = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY,90,30,300,80,hwnd,NULL,hInst,NULL);
        hWordLabel    = CreateWindow("STATIC","",WS_CHILD|WS_VISIBLE|SS_CENTER,20,120,360,30,hwnd,NULL,hInst,NULL);
        hUsedLabel    = CreateWindow("STATIC","Litere folosite:",WS_CHILD|WS_VISIBLE,20,155,360,20,hwnd,NULL,hInst,NULL);
        hHangmanLabel = CreateWindow("STATIC","",WS_CHILD|WS_VISIBLE|SS_LEFTNOWORDWRAP,20,180,180,80,hwnd,NULL,hInst,NULL);
        hInputBox     = CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,220,260,50,25,hwnd,(HMENU)IDC_INPUT_BOX,hInst,NULL);
        hGuessBtn     = CreateWindow("BUTTON","Ghiceste",WS_CHILD|WS_VISIBLE,280,260,100,25,hwnd,(HMENU)IDC_GUESS_BTN,hInst,NULL);
        hStatusLabel  = CreateWindow("STATIC","",WS_CHILD|WS_VISIBLE,20,300,360,20,hwnd,NULL,hInst,NULL);
        hNewGameBtn   = CreateWindow("BUTTON","Joc Nou",WS_CHILD|WS_VISIBLE|WS_DISABLED,100,330,100,30,hwnd,(HMENU)IDC_NEW_BTN,hInst,NULL);
        hExitBtn      = CreateWindow("BUTTON","Paraseste jocul",WS_CHILD|WS_VISIBLE|WS_DISABLED,220,330,120,30,hwnd,(HMENU)IDC_EXIT_BTN,hInst,NULL);
        srand((unsigned)time(NULL)); ResetAll(hwnd);
    } break;

    case WM_COMMAND:
        switch(LOWORD(wParam)) {
        case IDC_GUESS_BTN: OnGuess(hwnd); break;
        case IDC_NEW_BTN:   ResetAll(hwnd); break;
        case IDC_EXIT_BTN:  PostQuitMessage(0); break;
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd,msg,wParam,lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wcx = { sizeof(WNDCLASSEX) };
    wcx.lpfnWndProc   = WndProc;
    wcx.hInstance     = hInst;
    wcx.lpszClassName = "HangmanRandom";
    wcx.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wcx.hCursor       = LoadCursor(NULL,IDC_ARROW);
    RegisterClassEx(&wcx);

    HWND hwnd = CreateWindow("HangmanRandom","Hangman Multi-Level Random",
                             WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
                             CW_USEDEFAULT,CW_USEDEFAULT,420,390,
                             NULL,NULL,hInst,NULL);
    ShowWindow(hwnd,nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while(GetMessage(&msg,NULL,0,0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
