#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_USERS 100
#define DICT_SIZE 84000

struct User {
    char username[30];
    char password[30];
};

struct User users[MAX_USERS];
int registeredCount = 0;
char dictionary[DICT_SIZE][50];

// ================= PASSWORD INPUT =================
void inputPassword(char pass[]) {
    int i = 0;
    char ch;
    while (1) {
        ch = getch();
        if (ch == 13) { // Enter key
            pass[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8 && i > 0) { // Backspace
            i--;
            printf("\b \b");
        } else {
            pass[i++] = ch;
            printf("*");
        }
    }
}

// ================= INPUT VALIDATION =================
int scanInt(char *msg) {
    char buffer[50];
    int val, i;
    while (1) {
        printf("%s", msg);
        scanf("%s", buffer);
        int valid = 1;
        for (i = 0; buffer[i] != '\0'; i++) {
            if (!isdigit(buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            val = atoi(buffer);
            return val;
        } else {
            printf("Invalid input! Please enter a number only.\n");
            while (getchar() != '\n');
        }
    }
}

// ================= USER FUNCTIONS =================
void loadUsers() {
    FILE *fp = fopen("users.txt", "r");
    if (!fp) return;

    registeredCount = 0;
    while (fscanf(fp, "%s %s",
                  users[registeredCount].username,
                  users[registeredCount].password) == 2) {
        registeredCount++;
        if (registeredCount >= MAX_USERS) break;
    }
    fclose(fp);
}

void saveUser(struct User u) {
    FILE *fp = fopen("users.txt", "a");
    if (!fp) {
        printf("Error opening users.txt!\n");
        return;
    }
    fprintf(fp, "%s %s\n", u.username, u.password);
    fclose(fp);
}

int userExists(char uname[]) {
	int i;
    for (i = 0; i < registeredCount; i++) {
        if (strcmp(users[i].username, uname) == 0)
            return 1;
    }
    return 0;
}

// ================= DICTIONARY LOADER =================
void loadDictionary() {
    FILE *fp = fopen("dictionary.txt", "r");
    if (!fp) {
        printf("Error: dictionary.txt not found!\n");
        return;
    }
    int i = 0,j;
    char temp[50];
    while (fscanf(fp, "%s", temp) != EOF && i < DICT_SIZE) {
        int valid = 1;
        for ( j = 0; temp[j]; j++) {
            if (!isalpha(temp[j])) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            for ( j = 0; temp[j]; j++) {
                temp[j] = tolower(temp[j]);
            }
            strcpy(dictionary[i++], temp);
        }
    }
    fclose(fp);
    printf("Loaded %d clean words from dictionary.\n", i);
}

// ================= ANAGRAM UTILITIES =================
int isAnagram(char str1[], char str2[]) {
	int i;
    int count[256] = {0};
    if (strlen(str1) != strlen(str2))
        return 0;
    for (i = 0; str1[i]; i++) {
        count[(unsigned char)tolower(str1[i])]++;
        count[(unsigned char)tolower(str2[i])]--;
    }
    for (i = 0; i < 256; i++) {
        if (count[i] != 0) return 0;
    }
    return 1;
}

void anagramPairs() {
    char word1[50], word2[50];
    printf("\nEnter first word: ");
    scanf("%s", word1);
    printf("Enter second word: ");
    scanf("%s", word2);
    printf("\n=== Anagram Check ===\n");
    if (isAnagram(word1, word2) && strcmp(word1, word2) != 0)
        printf("%s <--> %s are Anagrams!\n", word1, word2);
    else
        printf("Not an anagram.\n");
}

void meaningfulAnagrams() {
    char word[50];
    int found = 0,i;
    printf("\nEnter a word: ");
    scanf("%s", word);
    for (i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
    printf("\nPossible Anagrams of '%s':\n", word);
    for (i = 0; i < DICT_SIZE && strlen(dictionary[i]) > 0; i++) {
        if (isAnagram(word, dictionary[i]) && strcmp(word, dictionary[i]) != 0) {
            printf("%s\n", dictionary[i]);
            found = 1;
        }
    }
    if (!found) printf("No meaningful anagrams found.\n");
}

void sortString(char *str) {
    int n = strlen(str),i,j;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (str[i] > str[j]) {
                char temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }
}

void groupAnagrams() {
	int i,j;
    int n = scanInt("\nHow many words? ");
    char words[n][50], keys[n][50];
    int used[n];
    int groupCount = 0;

    printf("Enter %d words:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%s", words[i]);
        strcpy(keys[i], words[i]);
        sortString(keys[i]);
        used[i] = 0;
    }

    printf("\n=== Anagram Groups ===\n");
    for (i = 0; i < n; i++) {
        if (used[i]) continue;
        printf("{ %s", words[i]);
        used[i] = 1;
        for ( j = i + 1; j < n; j++) {
            if (!used[j] && strcmp(keys[i], keys[j]) == 0) {
                printf(", %s", words[j]);
                used[j] = 1;
            }
        }
        printf(" }\n");
        groupCount++;
    }
    printf("\nTotal Anagram Groups: %d\n", groupCount);
}

// ================= AUTOCORRECT FEATURE =================
int min3(int a, int b, int c) {
    return (a < b && a < c) ? a : (b < c ? b : c);
}

int editDistance(char *a, char *b) {
	int i,j;
    int len1 = strlen(a), len2 = strlen(b);
    int dp[len1 + 1][len2 + 1];
    for (i = 0; i <= len1; i++)
        dp[i][0] = i;
    for (j = 0; j <= len2; j++)
        dp[0][j] = j;
    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            if (tolower(a[i - 1]) == tolower(b[j - 1]))
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + min3(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]);
        }
    }
    return dp[len1][len2];
}

void autocorrect() {
	int i;
    char word[50];
    printf("\nEnter a word to autocorrect: ");
    scanf("%s", word);
    int bestDist = 1000;
    char bestWord[50] = "";
    for (i = 0; i < DICT_SIZE && strlen(dictionary[i]) > 0; i++) {
        int dist = editDistance(word, dictionary[i]);
        if (dist < bestDist) {
            bestDist = dist;
            strcpy(bestWord, dictionary[i]);
        }
    }
    if (bestDist == 0)
        printf("'%s' is already correct!\n", word);
    else if (strlen(bestWord) > 0)
        printf("Did you mean: '%s'? (Edit distance: %d)\n", bestWord, bestDist);
    else
        printf("No suggestion found.\n");
}

// ================= PALINDROME CHECKER =================
void palindromeChecker() {
	int i;
    char word[100];
    printf("\nEnter a word to check palindrome: ");
    scanf("%s", word);
    int len = strlen(word);
    int isPalin = 1;
    for (i = 0; i < len / 2; i++) {
        if (tolower(word[i]) != tolower(word[len - i - 1])) {
            isPalin = 0;
            break;
        }
    }
    if (isPalin)
        printf("'%s' is a Palindrome!\n", word);
    else
        printf("'%s' is NOT a Palindrome.\n", word);
}

// ================= WORD STATISTICS =================
void wordStatistics() {
	int i;
    char word[50];
    printf("\nEnter a word to analyze: ");
    scanf("%s", word);
    int vowels = 0, consonants = 0, len = strlen(word);
    for (i = 0; i < len; i++) {
        char ch = tolower(word[i]);
        if (isalpha(ch)) {
            if (strchr("aeiou", ch)) vowels++;
            else consonants++;
        }
    }
    printf("Word: %s\nLength: %d\nVowels: %d\nConsonants: %d\n", word, len, vowels, consonants);
}

// ================= PATTERN SEARCH =================
void patternSearch() {
    char pattern[50];
    int i;
    printf("\nEnter a pattern to search: ");
    scanf("%s", pattern);
    int found = 0;
    printf("Words matching pattern '%s':\n", pattern);
    for (i = 0; i < DICT_SIZE && strlen(dictionary[i]) > 0; i++) {
        if (strstr(dictionary[i], pattern) != NULL) {
            printf("%s\n", dictionary[i]);
            found = 1;
        }
    }
    if (!found) printf("No matching words found.\n");
}

// ================= RHYMING WORDS FINDER =================
void rhymingWords() {
	int i;
    char suffix[50];
    printf("\nEnter suffix to find rhyming words: ");
    scanf("%s", suffix);
    int found = 0;
    int len = strlen(suffix);
    printf("Words ending with '%s':\n", suffix);
    for (i = 0; i < DICT_SIZE && strlen(dictionary[i]) > 0; i++) {
        int wordLen = strlen(dictionary[i]);
        if (wordLen >= len && strcmp(dictionary[i] + wordLen - len, suffix) == 0) {
            printf("%s\n", dictionary[i]);
            found = 1;
        }
    }
    if (!found) printf("No words found ending with '%s'\n", suffix);
}

// ================= COUNT SPECIFIC CHARACTER =================
void countCharacter() {
	int i;
    char word[50], ch;
    printf("\nEnter a word: ");
    scanf("%s", word);
    printf("Enter character to count: ");
    scanf(" %c", &ch);
    int count = 0;
    for (i = 0; word[i]; i++) {
        if (tolower(word[i]) == tolower(ch)) count++;
    }
    printf("Character '%c' occurs %d times in '%s'\n", ch, count, word);
}

// ================= SCRAMBLE WORD GAME =================
void scrambleWord() {
	int i;
    if (DICT_SIZE == 0) {
        printf("Dictionary is empty!\n");
        return;
    }
    srand(time(NULL));
    int index;
    while (1) {
        index = rand() % DICT_SIZE;
        if (strlen(dictionary[index]) > 2) break;
    }
    char original[50];
    strcpy(original, dictionary[index]);
    char scrambled[50];
    strcpy(scrambled, original);

    int len = strlen(scrambled);
    for (i = 0; i < len; i++) {
        int j = rand() % len;
        char temp = scrambled[i];
        scrambled[i] = scrambled[j];
        scrambled[j] = temp;
    }

    printf("\nGuess the word from the scrambled letters: %s\n", scrambled);
    char guess[50];
    int attempts = 3;
    while (attempts--) {
        printf("Your guess (%d attempts left): ", attempts + 1);
        scanf("%s", guess);
        for (i = 0; guess[i]; i++) guess[i] = tolower(guess[i]);
        if (strcmp(guess, original) == 0) {
            printf("Correct! The word was '%s'.\n", original);
            return;
        } else {
            printf("Incorrect!\n");
        }
    }
    printf("Out of attempts! The correct word was '%s'.\n", original);
}

// ================= FEATURE 11: WILDCARD PATTERN MATCHER =================
int matchPattern(const char *word, const char *pattern) {
    while (*pattern && *word) {
        if (*pattern == '?') {
            pattern++;
            word++;
        } else if (tolower(*pattern) == tolower(*word)) {
            pattern++;
            word++;
        } else {
            return 0;
        }
    }
    return (*pattern == '\0' && *word == '\0');
}

void wildcardPatternMatcher() {
	int i;
    char pattern[50];
    int found = 0;
    printf("\nEnter a pattern (use '?' for any letter): ");
    scanf("%s", pattern);
    printf("\nWords matching '%s':\n", pattern);
    for (i = 0; i < DICT_SIZE && strlen(dictionary[i]) > 0; i++) {
        if (matchPattern(dictionary[i], pattern)) {
            printf("%s\n", dictionary[i]);
            found = 1;
        }
    }
    if (!found) printf("No matching words found.\n");
}

// ================= USER MENU =================
void userMenu(char uname[]) {
    int choice;
    do {
        printf("\n--- USER MENU (Welcome %s) ---\n", uname);
        printf("1. Find Anagram Pairs (2 words only)\n");
        printf("2. Find Meaningful Anagrams\n");
        printf("3. Group Anagram Sets & Count\n");
        printf("4. Autocorrect a Word\n");
        printf("5. Palindrome Checker\n");
        printf("6. Word Statistics\n");
        printf("7. Pattern Search\n");
        printf("8. Rhyming Words Finder\n");
        printf("9. Count Specific Character\n");
        printf("10. Scramble Word Game\n");
        printf("11. Wildcard Pattern Matcher (New!)\n");
        printf("12. Logout\n");
        choice = scanInt("Enter your choice: ");
        system("cls");
        switch (choice) {
            case 1: anagramPairs(); break;
            case 2: meaningfulAnagrams(); break;
            case 3: groupAnagrams(); break;
            case 4: autocorrect(); break;
            case 5: palindromeChecker(); break;
            case 6: wordStatistics(); break;
            case 7: patternSearch(); break;
            case 8: rhymingWords(); break;
            case 9: countCharacter(); break;
            case 10: scrambleWord(); break;
            case 11: wildcardPatternMatcher(); break;
            case 12: printf("Logging out...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 12);
}

// ================= MAIN FUNCTION =================
int main() {
    int mainChoice;
    char uname[30], pass[30];
    printf("==== WORD UTILITIES (ANAGRAM TOOLS) ====\n");
    loadUsers();
    loadDictionary();
    do {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        mainChoice = scanInt("Enter your choice: ");
        system("cls");
        switch (mainChoice) {
            case 1:
                if (registeredCount >= MAX_USERS) {
                    printf("User limit reached!\n");
                } else {
                    printf("\n--- Register ---\n");
                    printf("Enter Username: ");
                    scanf("%s", uname);
                    if (userExists(uname)) {
                        printf("Username already exists! Try another.\n");
                        break;
                    }
                    strcpy(users[registeredCount].username, uname);
                    printf("Enter Password: ");
                    inputPassword(users[registeredCount].password);
                    saveUser(users[registeredCount]);
                    registeredCount++;
                    printf("Registration Successful!\n");
                }
                break;
            case 2:
                if (registeredCount == 0) {
                    printf("No user registered yet!\n");
                } else {
                	int i;
                    printf("\n--- Login ---\n");
                    printf("Enter Username: ");
                    scanf("%s", uname);
                    printf("Enter Password: ");
                    inputPassword(pass);
                    int found = 0;
                    for (i = 0; i < registeredCount; i++) {
                        if (strcmp(users[i].username, uname) == 0 &&
                            strcmp(users[i].password, pass) == 0) {
                            printf("\nLogin Successful! Welcome %s\n", uname);
                            userMenu(uname);
                            found = 1;
                            break;
                        }
                    }
                    if (!found)
                        printf("Login Failed! Wrong Username/Password.\n");
                }
                break;
            case 3:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (mainChoice != 3);
    return 0;
}

