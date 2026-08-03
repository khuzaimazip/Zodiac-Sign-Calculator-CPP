#include <iostream>
#include <fstream>
#include <string>
#include <limits> // Required for numeric_limits
using namespace std;

class ZodiacCalculator {
public:
    string determineZodiac(int day, int month) {
        if ((month == 3 && day >= 21) || (month == 4 && day <= 19)) return "Aries";
        else if ((month == 4 && day >= 20) || (month == 5 && day <= 20)) return "Taurus";
        else if ((month == 5 && day >= 21) || (month == 6 && day <= 20)) return "Gemini";
        else if ((month == 6 && day >= 21) || (month == 7 && day <= 22)) return "Cancer";
        else if ((month == 7 && day >= 23) || (month == 8 && day <= 22)) return "Leo";
        else if ((month == 8 && day >= 23) || (month == 9 && day <= 22)) return "Virgo";
        else if ((month == 9 && day >= 23) || (month == 10 && day <= 22)) return "Libra";
        else if ((month == 10 && day >= 23) || (month == 11 && day <= 21)) return "Scorpio";
        else if ((month == 11 && day >= 22) || (month == 12 && day <= 21)) return "Sagittarius";
        else if ((month == 12 && day >= 22) || (month == 1 && day <= 19)) return "Capricorn";
        else if ((month == 1 && day >= 20) || (month == 2 && day <= 18)) return "Aquarius";
        else if ((month == 2 && day >= 19) || (month == 3 && day <= 20)) return "Pisces";
        else return "Invalid Date";
    }

    string getDescription(const string& zodiacSign) {
        if (zodiacSign == "Aries") return "Bold and ambitious, Aries dives headfirst into challenges.";
        if (zodiacSign == "Taurus") return "Reliable and patient, Taurus enjoys life’s finer things.";
        if (zodiacSign == "Gemini") return "Versatile and expressive, Gemini loves learning and sharing ideas.";
        if (zodiacSign == "Cancer") return "Intuitive and caring, Cancer values family and home.";
        if (zodiacSign == "Leo") return "Charismatic and confident, Leo enjoys the spotlight.";
        if (zodiacSign == "Virgo") return "Practical and analytical, Virgo excels at problem-solving.";
        if (zodiacSign == "Libra") return "Charming and diplomatic, Libra seeks balance in life.";
        if (zodiacSign == "Scorpio") return "Passionate and resourceful, Scorpio is fiercely loyal.";
        if (zodiacSign == "Sagittarius") return "Adventurous and independent, Sagittarius loves freedom.";
        if (zodiacSign == "Capricorn") return "Disciplined and ambitious, Capricorn values hard work.";
        if (zodiacSign == "Aquarius") return "Innovative and unique, Aquarius thrives on creativity.";
        if (zodiacSign == "Pisces") return "Compassionate and artistic, Pisces values emotional connections.";
        return "No description available.";
    }
};

void saveHistory(const string& username, const string& sign) {
    ofstream file("user_history.txt", ios::app);
    file << username << " is " << sign << "\n";
    file.close();
    cout << "History saved successfully.\n";
}

void viewHistory() {
    ifstream file("user_history.txt");
    if (!file) {
        cout << "No history found. Start by calculating your zodiac sign first.\n";
        return;
    }

    cout << "\n--- User History ---\n";
    string line;
    while (getline(file, line)) {
        cout << line << "\n";
    }
    file.close();
}

int main() {
    string username;
    int choice, day, month;
    ZodiacCalculator zodiac;

    while (true) {
        cout << "\n--- Zodiac Sign Calculator ---\n";
        cout << "1. Calculate Zodiac Sign\n";
        cout << "2. View History\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        // Handling invalid input (if user enters letters instead of numbers)
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            // Buffer clean kar rahe hain taake getline proper kaam kare
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter your name: ";
            getline(cin, username); // Is se full name space ke sath bhi read hoga

            cout << "Enter your birth day: ";
            cin >> day;
            cout << "Enter your birth month: ";
            cin >> month;

            string sign = zodiac.determineZodiac(day, month);
            if (sign == "Invalid Date") {
                cout << "Invalid date entered. Please try again.\n";
            } else {
                cout << "\nHello, " << username << "! Your Zodiac Sign is: " << sign << "\n";
                cout << "Description: " << zodiac.getDescription(sign) << "\n";

                // Save to history
                saveHistory(username, sign);
            }
        } else if (choice == 2) {
            viewHistory();
        } else if (choice == 3) {
            cout << "Thank you for using the Zodiac Sign Calculator. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
