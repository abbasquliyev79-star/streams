#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Applier
{
public:
    string name;
    int age;
    string speciality;
    string text;

    Applier()
    {
    }

    Applier(string name, int age, string speciality, string text)
    {
        this->name = name;
        this->age = age;
        this->speciality = speciality;
        this->text = text;
    }

    void Show()
    {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Speciality: " << speciality << endl;
        cout << "Text: " << text << endl;
        cout << "-----------------\n";
    }
};

class Company
{
private:
    Applier** appliers;
    int count;

public:
    Company()
    {
        appliers = nullptr;
        count = 0;
    }

    void HireUp(Applier* cv)
    {
        Applier** temp = new Applier * [count + 1];

        for (int i = 0; i < count; i++)
            temp[i] = appliers[i];

        temp[count] = cv;

        delete[] appliers;
        appliers = temp;

        count++;
    }

    void ShowAllCV()
    {
        for (int i = 0; i < count; i++)
            appliers[i]->Show();
    }

    void WriteToFile(string filename)
    {
        ofstream file(filename);

        file << count << endl;

        for (int i = 0; i < count; i++)
        {
            file << appliers[i]->name << endl;
            file << appliers[i]->age << endl;
            file << appliers[i]->speciality << endl;
            file << appliers[i]->text << endl;
        }

        file.close();
    }

    void ReadFromFile(string filename)
    {
        ifstream file(filename);

        if (!file)
        {
            cout << "File tapilmadi!\n";
            return;
        }

        int size;
        file >> size;
        file.ignore();

        for (int i = 0; i < size; i++)
        {
            string name;
            int age;
            string speciality;
            string text;

            getline(file, name);

            file >> age;
            file.ignore();

            getline(file, speciality);
            getline(file, text);

            HireUp(
                new Applier(
                    name,
                    age,
                    speciality,
                    text
                )
            );
        }

        file.close();
    }

    ~Company()
    {
        for (int i = 0; i < count; i++)
            delete appliers[i];

        delete[] appliers;
    }
};

int main()
{
    Applier* cv1 =
        new Applier(
            "Ceyhun",
            18,
            "IT",
            "Junior Developer"
        );

    Applier* cv2 =
        new Applier(
            "Sebine",
            17,
            "Designer",
            "Photoshop Expert"
        );

    Company company;

    company.HireUp(cv1);
    company.HireUp(cv2);

    company.WriteToFile("company.txt");

    Company company2;

    company2.ReadFromFile("company.txt");

    cout << "\nLoaded CVs:\n\n";

    company2.ShowAllCV();

    return 0;
}