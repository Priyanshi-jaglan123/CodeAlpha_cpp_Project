#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

class Courses
{
private:
    string subject;
    float int_marks;
    float ext_marks;
    int credits;

public:
    Courses() : subject(""), int_marks(0), ext_marks(0), credits(0) {}

    Courses(string subject, float int_marks, float ext_marks, int credits)
    {
        this->subject = subject;
        this->int_marks = int_marks;
        this->ext_marks = ext_marks;
        this->credits = credits;
    }
    
    float Obtained_marks() const
    {   if(int_marks <= 30 && ext_marks <=70)
            return int_marks + ext_marks;
        return max(int_marks,ext_marks);
    }

    string grade(int Total_marks) const
    {
        float marks_obtained = Obtained_marks();
        float percentage = (marks_obtained / Total_marks) * 100;

        if (percentage >= 90)
            return "O";
        else if (percentage >= 80 )
            return "A+";
        else if (percentage >= 70 )
            return "A";
        else if (percentage >= 60)
            return "B+";
        else if (percentage >= 50 )
            return "B";
        else if (percentage >= 40 )
            return "C+";
        else 
            return "F";
                        
    }
    int grade_points(string grade) const
    {
        // out of 10
        if (grade == "O")
            return 10;
        else if (grade == "A+")
            return 9;
        else if (grade == "A")
            return 8;
        else if (grade == "B+")
            return 7;
        else if (grade == "B")
            return 6;
        else if(grade == "C+")
            return 5;
        else
            return 0;

    }
    int getCredits() const
    {
        return credits;
    }

    float gradePointValue(int totalMarks = 100) const       // give total marks accordingly
    {
        return static_cast<float>(grade_points(grade(totalMarks)));
    }

    float weightedPoints() const
    {
        return getCredits() * gradePointValue();
    }

    void display_courseData() const
    {
        const int total_marks = 100;
        string final_grade = grade(total_marks);

        cout << "Subject : " << subject << endl;
        cout << "Internal marks : " << int_marks << endl;
        cout << "External marks : " << ext_marks << endl;
        cout << "Credit Points : " << credits << endl;
        cout << "Grade : " << final_grade << endl;
        cout << "Grade Points: " << grade_points(final_grade) << endl;
    }
    void display() const
    {
        cout << left << setw(15) << subject
             << setw(10) << credits
             << setw(10) << grade(100)
             << setw(10) << weightedPoints() << endl;
    }
};

class SGPA{
private:
    vector<Courses> courses;

public:
    void inputCourses(){
        int n;
        cout << "Enter Number of Courses : ";
        cin >> n;

        // vector<Courses> Riya(n);

        for (int i = 0; i < n; i++)
        {
            string subject;
            float int_marks;
            float ext_marks;
            int credits;

            cout << "Enter subject name: ";
            cin >> ws;
            getline(cin, subject);
            cout << "Enter internal marks, external marks, credits: ";
            cin >> int_marks >> ext_marks >> credits;

            // Courses c(subject, int_marks, ext_marks, credits);
            // courses.push_back(c);
            courses.emplace_back(subject,int_marks,ext_marks,credits);
        }
    }
    int getTotalCredits() const
    {
        int total = 0;

        for (const auto &c : courses)
            total += c.getCredits();

        return total;
    }
    float calculateSGPA()
    {
        float totalCredits = 0.0f;
        float totalWeightedPoints = 0.0f;

        for (const auto &c : courses)
        {
            totalCredits += c.getCredits();
            totalWeightedPoints += c.weightedPoints();
        }

        if (totalCredits == 0.0f)
            return 0.0f;

        return totalWeightedPoints / totalCredits;
    }
    void displayCourses()
    {
        cout << "\nCourse Details\n";
        cout << left << setw(15) << "Course"
             << setw(10) << "Credits"
             << setw(10) << "Grade"
             << setw(10) << "Weighted Points" << endl;

        for (const auto &c : courses)
            c.display();
    }
};

// CGPA Class
class CGPA
{
private:
    vector<float> semesterGPA;
    vector<int> semesterCredits;

public:
    void addSemester(float gpa, int credits)
    {
        semesterGPA.push_back(gpa);
        semesterCredits.push_back(credits);
    }

    float calculateCGPA()
    {
        float totalPoints = 0;
        int totalCredits = 0;

        for (int i = 0; i < semesterGPA.size(); i++)
        {
            totalPoints += semesterGPA[i] * semesterCredits[i];
            totalCredits += semesterCredits[i];
        }

        if (totalCredits == 0)
            return 0;

        return totalPoints / totalCredits;
    }
};

int main()
{
    SGPA sem1;
    CGPA student;
    sem1.inputCourses();
    float sgpa1 = sem1.calculateSGPA();

    sem1.displayCourses();

    cout << fixed << setprecision(2);
    cout << "\nSemester GPA = " << sgpa1 << endl;

    SGPA sem2;
    sem2.inputCourses();
    float sgpa2 = sem2.calculateSGPA();

    sem2.displayCourses();

    cout << fixed << setprecision(2);
    cout << "\nSemester GPA = " << sgpa2 << endl;

   student.addSemester(sgpa1, sem1.getTotalCredits());
    student.addSemester(sgpa2, sem2.getTotalCredits());

    cout << "Overall CGPA = " << student.calculateCGPA() << endl;

    return 0;
}