// Name: Kelsee Keys
// Course: CIS 25
// Date: 12/12/2026
// Assignment: Module 9 / Using AI to Expand Your Application

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Prototype1: AI Study Recommendation Assistant
void generateAIRecommendation(string studentName,
                              double pointsEarned,
                              double pointsPossible)
{
    // Validate student information
    if (studentName.empty() || pointsPossible <= 0 ||
        pointsEarned < 0 || pointsEarned > pointsPossible)
    {
        cout << "\nInvalid student information.\n";
        return;
    }

    // Calculate grade percentage
    double percentage =
        (pointsEarned / pointsPossible) * 100;

    cout << "\n====================================\n";
    cout << "     AI STUDY RECOMMENDATIONS\n";
    cout << "====================================\n";

    cout << "Student: " << studentName << endl;
    cout << fixed << setprecision(2);
    cout << "Current Grade: " << percentage << "%\n";

    // Simulated AI analysis
    if (percentage >= 90)
    {
        cout << "\nAI Analysis: Excellent Performance!\n";
        cout << "Recommendations:\n";
        cout << "- Continue your current study habits.\n";
        cout << "- Challenge yourself with advanced topics.\n";
        cout << "- Help classmates when possible.\n";
    }
    else if (percentage >= 80)
    {
        cout << "\nAI Analysis: Good Performance!\n";
        cout << "Recommendations:\n";
        cout << "- Review your notes regularly.\n";
        cout << "- Practice challenging assignments.\n";
        cout << "- Continue building your knowledge.\n";
    }
    else if (percentage >= 70)
    {
        cout << "\nAI Analysis: Room for Improvement.\n";
        cout << "Recommendations:\n";
        cout << "- Spend more time reviewing class notes.\n";
        cout << "- Complete additional practice problems.\n";
        cout << "- Ask your instructor for clarification.\n";
    }
    else
    {
        cout << "\nAI Analysis: Additional Support Recommended.\n";
        cout << "Recommendations:\n";
        cout << "- Create a daily study schedule.\n";
        cout << "- Review topics you find difficult.\n";
        cout << "- Attend tutoring or study sessions.\n";
        cout << "- Ask your instructor for extra guidance.\n";
    }

    cout << "\nKeep up the great work!\n";
    cout << "====================================\n";
}

// Example program
int main()
{
    string studentName = "Taylor";

    double pointsEarned = 75;
    double pointsPossible = 100;

    generateAIRecommendation(
        studentName,
        pointsEarned,
        pointsPossible
    );

    return 0;
}
