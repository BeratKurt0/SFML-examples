/**
 * @file ders_menusu.c
 * @brief Dersleri listeleyen ve seçileni çalıştıran menü.
 *
 * Visual Studio projesinin exe'si bu dosyadır.
 *
 * | Yazılan      | Sonuç                                                 |
 * |--------------|-------------------------------------------------------|
 * | `3`          | 3 numaralı klasörü veya dersi açar                    |
 * | `asal`       | Adında "asal" geçen dersleri listeler                 |
 * | Enter        | Son çalıştırılan dersi yeniden başlatır               |
 * | `0`          | Bir önceki listeye döner; ilk listede programı kapatır |
 *
 * Komut satırında ders adı verilirse menü açılmaz: `SFML.exe pong`
 *
 * Her ders ayrı bir DLL'dir (bkz. Ders.targets). Ders bitince program da biter;
 * böylece bir dersin açık bıraktığı hiçbir şey ötekini etkilemez.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_LESSONS 1000 /* en fazla ders */
#define MAX_TEXT 512     /* en uzun satır */

/** Menüdeki bir ders. */
typedef struct {
    char name[MAX_TEXT];   /* ad: 02_C_Dersleri/01_merhaba_dunya */
    char source[MAX_TEXT]; /* kaynak dosya */
} Lesson;

typedef int (*MainFunction)(int argc, char *argv[]);

static Lesson lessons[MAX_LESSONS]; /* dersler */
static int lessonCount = 0;
static wchar_t programFolder[MAX_PATH]; /* exe'nin klasörü, sonunda \ ile */

/** @brief Programın yanındaki bir dosyayı açar. */
static FILE *openFile(const wchar_t *name, const wchar_t *mode) {
    wchar_t path[MAX_PATH * 2]; /* yol */
    swprintf(path, MAX_PATH * 2, L"%ls%ls", programFolder, name);
    return _wfopen(path, mode);
}

/** @brief UTF-8 yolu verilen kaynak dosyayı okumak için açar. */
static FILE *openSource(const char *path) {
    wchar_t widePath[MAX_TEXT]; /* yol */
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, widePath, MAX_TEXT) == 0) {
        return NULL;
    }
    return _wfopen(widePath, L"rb");
}

/** @brief Satır sonunu siler. */
static void trimLine(char *text) {
    text[strcspn(text, "\r\n")] = '\0';
}

/** @brief Dersin bulunduğu klasörün uzunluğu: "03_Projeler/Oyunlar/yilan" için 19. */
static int folderLength(const char *name) {
    const char *slash = strrchr(name, '/');
    return slash == NULL ? 0 : (int)(slash - name);
}

/** @brief qsort için: önce klasöre, sonra ada göre sıralar. */
static int compareLessons(const void *a, const void *b) {
    const char *first = ((const Lesson *)a)->name;  /* birinci */
    const char *second = ((const Lesson *)b)->name; /* ikinci */
    char folder1[MAX_TEXT], folder2[MAX_TEXT];      /* klasörler */

    snprintf(folder1, MAX_TEXT, "%.*s", folderLength(first), first);
    snprintf(folder2, MAX_TEXT, "%.*s", folderLength(second), second);
    int order = strcmp(folder1, folder2); /* sıra */
    return order != 0 ? order : strcmp(first, second);
}

/** @brief Derleme sırasında oluşturulan `dersler.txt` listesini okur. */
static void readLessons(void) {
    char line[MAX_TEXT * 2]; /* satır */
    FILE *file = openFile(L"dersler.txt", L"r");

    if (file == NULL) {
        return;
    }
    while (lessonCount < MAX_LESSONS && fgets(line, sizeof(line), file) != NULL) {
        char *text = strncmp(line, "\xEF\xBB\xBF", 3) == 0 ? line + 3 : line; /* BOM atlanır */
        char *separator = strchr(text, '|');                                 /* ayırıcı */

        trimLine(text);
        if (separator == NULL) {
            continue;
        }
        *separator = '\0';
        for (char *c = text; *c != '\0'; c++) {
            if (*c == '\\') {
                *c = '/';
            }
        }
        snprintf(lessons[lessonCount].name, MAX_TEXT, "%s", text);
        snprintf(lessons[lessonCount].source, MAX_TEXT, "%s", separator + 1);
        lessonCount++;
    }
    fclose(file);
    qsort(lessons, (size_t)lessonCount, sizeof(Lesson), compareLessons);

    /* Birden çok dosyalı programlar listede bir kez kalır; main.* dosyası seçilir. */
    int last = -1; /* tutulan son ders */
    for (int i = 0; i < lessonCount; i++) {
        if (last >= 0 && strcmp(lessons[last].name, lessons[i].name) == 0) {
            if (strstr(lessons[i].source, "\\main.") != NULL) {
                lessons[last] = lessons[i];
            }
        } else {
            lessons[++last] = lessons[i];
        }
    }
    lessonCount = last + 1;
}

/** @brief Dersin kaynak dosyasındaki `@brief` açıklamasını okur. */
static void readTitle(const Lesson *lesson, char *title, size_t size) {
    char line[MAX_TEXT];
    FILE *file = openSource(lesson->source);

    title[0] = '\0';
    if (file == NULL) {
        return;
    }
    for (int i = 0; i < 10 && fgets(line, sizeof(line), file) != NULL; i++) {
        const char *start = strstr(line, "@brief ");
        if (start != NULL) {
            snprintf(title, size, "%s", start + strlen("@brief "));
            trimLine(title);
            break;
        }
    }
    fclose(file);
}

/** @brief Bir satır okur; girdi bittiyse 0 döndürür. */
static int readLine(const char *question, char *answer, int size) {
    printf("%s", question);
    fflush(stdout);
    if (fgets(answer, size, stdin) == NULL) {
        return 0;
    }
    trimLine(answer);
    return 1;
}

/** @brief Dersin DLL'ini yükler ve main() fonksiyonunu çağırır. */
static int runLesson(const Lesson *lesson) {
    wchar_t path[MAX_PATH * 2];
    FILE *last = openFile(L"son_ders.txt", L"w"); /* Enter ile yeniden başlatmak için */

    if (last != NULL) {
        fputs(lesson->name, last);
        fclose(last);
    }

    swprintf(path, MAX_PATH * 2, L"%lsdersler\\%hs.dll", programFolder, lesson->name);
    for (wchar_t *c = path; *c != L'\0'; c++) {
        if (*c == L'/') {
            *c = L'\\';
        }
    }

    HMODULE library = LoadLibraryW(path); /* ders */
    if (library == NULL) {
        printf("Ders açılamadı: %s (hata %lu)\n", lesson->name, GetLastError());
        return 1;
    }

    /* Dönüşüm void* üzerinden yapılır; doğrudan yapılırsa derleyici uyarır. */
    MainFunction start = (MainFunction)(void *)GetProcAddress(library, "main");
    if (start == NULL) {
        printf("Derste main() bulunamadı: %s\n", lesson->name);
        return 1;
    }

    char *arguments[] = {(char *)lesson->name, NULL}; /* argv */
    printf("\n=== %s ===\n\n", lesson->name);
    fflush(stdout);
    int result = start(1, arguments); /* dersin döndürdüğü değer */
    fflush(stdout);
    return result;
}

/** @brief Son çalıştırılan dersi bulur; yoksa NULL. */
static const Lesson *findLastLesson(void) {
    char name[MAX_TEXT] = "";
    FILE *file = openFile(L"son_ders.txt", L"r");

    if (file != NULL) {
        if (fgets(name, sizeof(name), file) == NULL) {
            name[0] = '\0';
        }
        fclose(file);
    }
    for (int i = 0; i < lessonCount; i++) {
        if (strcmp(lessons[i].name, name) == 0) {
            return &lessons[i];
        }
    }
    return NULL;
}

/** @brief Adında veya klasöründe aranan metin geçen dersleri bulur. */
static int findLessons(const char *text, int exactFolder, const Lesson *found[]) {
    int count = 0;
    for (int i = 0; i < lessonCount; i++) {
        const char *name = lessons[i].name;
        int matches; /* uyuyor mu? */

        if (exactFolder) {
            int length = folderLength(name);
            matches = (int)strlen(text) == length && strncmp(name, text, (size_t)length) == 0;
        } else {
            matches = strstr(name, text) != NULL;
        }
        if (matches) {
            found[count++] = &lessons[i];
        }
    }
    return count;
}

/** @brief Dersleri listeler ve seçileni döndürür; seçilmezse NULL. */
static const Lesson *chooseLesson(const Lesson *const list[], int count) {
    char answer[MAX_TEXT]; /* cevap */
    char title[MAX_TEXT];  /* başlık */

    printf("\n");
    for (int i = 0; i < count; i++) {
        const char *name = list[i]->name;
        const char *shortName = name + folderLength(name); /* klasörsüz ad */
        if (*shortName == '/') {
            shortName++;
        }
        readTitle(list[i], title, sizeof(title));
        printf("  %3d  %-34s %s\n", i + 1, shortName, title);
    }

    while (readLine("\nDers numarası (geri: 0): ", answer, sizeof(answer))) {
        int number = atoi(answer); /* numara */
        if (number >= 1 && number <= count) {
            return list[number - 1];
        }
        if (strcmp(answer, "0") == 0) {
            return NULL;
        }
        printf("1 ile %d arasında bir sayı yazın.\n", count);
    }
    return NULL;
}

/** @brief Klasörleri listeler ve ders seçtirir; çıkılırsa NULL. */
static const Lesson *showMenu(void) {
    static const Lesson *found[MAX_LESSONS]; /* bulunan dersler */
    static const char *folders[MAX_LESSONS]; /* her klasörün ilk dersinin adı */
    char answer[MAX_TEXT];

    while (1) {
        int folderCount = 0;                   /* klasör sayısı */
        const Lesson *last = findLastLesson(); /* son ders */

        printf("\nDERS KLASÖRLERİ (%d program)\n\n", lessonCount);
        for (int i = 0; i < lessonCount; i++) {
            const char *name = lessons[i].name;
            int length = folderLength(name);
            int known = 0; /* listelendi mi? */
            for (int j = 0; j < folderCount && !known; j++) {
                known = folderLength(folders[j]) == length && strncmp(folders[j], name, (size_t)length) == 0;
            }
            if (!known) {
                folders[folderCount++] = name;
                printf("  %3d  %.*s\n", folderCount, length, name);
            }
        }

        if (last != NULL) {
            printf("\nEnter: %s\n", last->name);
        }
        if (!readLine("\nKlasör numarası veya ders adı (çıkış: 0): ", answer, sizeof(answer)) ||
            strcmp(answer, "0") == 0) {
            return NULL;
        }
        if (answer[0] == '\0') {
            if (last != NULL) {
                return last;
            }
            continue;
        }

        int count;                 /* bulunan ders sayısı */
        int number = atoi(answer); /* klasör numarası */
        size_t digits = strspn(answer, "0123456789");
        if (answer[digits] == '\0' && number >= 1 && number <= folderCount) {
            char folder[MAX_TEXT]; /* klasör */
            snprintf(folder, sizeof(folder), "%.*s", folderLength(folders[number - 1]), folders[number - 1]);
            count = findLessons(folder, 1, found);
        } else {
            count = findLessons(answer, 0, found);
        }

        if (count == 0) {
            printf("\"%s\" adında bir ders yok.\n", answer);
            continue;
        }
        const Lesson *chosen = chooseLesson(found, count); /* seçilen */
        if (chosen != NULL) {
            return chosen;
        }
    }
}

int main(int argc, char *argv[]) {
    static const Lesson *found[MAX_LESSONS];
    const Lesson *lesson = NULL; /* çalıştırılacak ders */

    SetConsoleOutputCP(CP_UTF8); /* Türkçe karakterler için */

    GetModuleFileNameW(NULL, programFolder, MAX_PATH);
    wchar_t *slash = wcsrchr(programFolder, L'\\');
    if (slash != NULL) {
        slash[1] = L'\0';
    }

    readLessons();
    if (lessonCount == 0) {
        printf("Ders bulunamadı. Projeyi yeniden derleyin.\n");
        return 1;
    }

    if (argc > 1) {
        for (char *c = argv[1]; *c != '\0'; c++) {
            if (*c == '\\') {
                *c = '/'; /* adlar / ile saklanır */
            }
        }
        int count = findLessons(argv[1], 0, found);
        for (int i = 0; i < count; i++) {
            const char *name = found[i]->name;
            int length = folderLength(name);
            const char *shortName = length > 0 ? name + length + 1 : name;
            if (count == 1 || strcmp(name, argv[1]) == 0 || strcmp(shortName, argv[1]) == 0) {
                lesson = found[i];
                break;
            }
        }
        if (lesson == NULL && count > 0) {
            lesson = chooseLesson(found, count);
        } else if (count == 0) {
            printf("\"%s\" adında bir ders yok.\n", argv[1]);
            return 1;
        }
    } else {
        lesson = showMenu();
    }
    return lesson == NULL ? 0 : runLesson(lesson);
}
