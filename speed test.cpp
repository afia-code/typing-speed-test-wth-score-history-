#include<iostream>
#include<fstream>

using namespace std;

int loadSentences(char sentences[][100]);
int findLength(char arr[]);
float calculateAccuracy(char* original, char* typed);
float calculateWPM(int chars, float seconds);
void growArray(float*& arr, int& capacity);
void saveHistory(float* acc, float* wpm, int rounds);
void showHistory();

int main()
{
    char sentences[10][100];

    int totalSentences = loadSentences(sentences);

    if (totalSentences == 0)
    {
        cout << "No sentences found!" << endl;
        return 0;
    }

    int capacity = 2;
    int rounds = 0;

    float* accuracyHistory = new float[capacity];
    float* wpmHistory = new float[capacity];

    char choice;

    do
    {
        if (rounds == capacity)
        {
            growArray(accuracyHistory, capacity);
            growArray(wpmHistory, capacity);
        }

        int index = rounds % totalSentences;

        cout << "\n=================================\n";
        cout << "Sentence:\n";
        cout << sentences[index] << endl;

        char typed[100];

        cin.ignore();

        cout << "\nType the sentence:\n";
        cin.getline(typed, 100);

        float seconds;

        cout << "Enter time taken (seconds): ";
        cin >> seconds;

        int chars = findLength(typed);

        float accuracy = calculateAccuracy(sentences[index], typed);

        float wpm = calculateWPM(chars, seconds);

        accuracyHistory[rounds] = accuracy;
        wpmHistory[rounds] = wpm;

        cout << "Accuracy = " << accuracy << "%";

        cout << "WPM = " << wpm << endl;

        rounds++;

        cout << "Play Again? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    saveHistory(accuracyHistory, wpmHistory, rounds);

    cout << "\n\n===== SCORE HISTORY =====\n";

    showHistory();

    delete[] accuracyHistory;
    delete[] wpmHistory;

    return 0;
}

int loadSentences(char sentences[][100])
{
    ifstream fin("sentences.txt");

    int count = 0;

    while (fin.getline(sentences[count], 100))
    {
        count++;
    }

    fin.close();

    return count;
}

int findLength(char arr[])
{
    int count = 0;

    while (arr[count] != '\0')
    {
        count++;
    }

    return count;
}

float calculateAccuracy(char* original,
    char* typed)
{
    int correct = 0;

    int total = findLength(original);

    while (*original != '\0' && *typed != '\0')
    {
        if (*original == *typed)
        {
            correct++;
        }

        original++;
        typed++;
    }

    return (correct * 100.0) / total;
}

float calculateWPM(int chars, float seconds)
{
    if (seconds <= 0)
    {
        return 0;
    }

    float minutes = seconds / 60.0;

    return (chars / 5.0) / minutes;
}

void growArray(float*& arr, int& capacity)
{
    int newCapacity = capacity * 2;

    float* temp = new float[newCapacity];

    for (int i = 0; i < capacity; i++)
    {
        temp[i] = arr[i];
    }

    delete[] arr;

    arr = temp;

    capacity = newCapacity;
}

void saveHistory(float* acc, float* wpm, int rounds)
{
    ofstream fout("history.txt");

    for (int i = 0; i < rounds; i++)
    {
        fout << "Round " << i + 1 << endl;

        fout << "Accuracy = " << acc[i] << "%" << endl;

        fout << "WPM = " << wpm[i] << endl;

        fout << endl;
    }

    fout.close();
}

void showHistory()
{
    ifstream fin("history.txt");

    char line[100];

    while (fin.getline(line, 100))
    {
        cout << line << endl;
    }

    fin.close();
}