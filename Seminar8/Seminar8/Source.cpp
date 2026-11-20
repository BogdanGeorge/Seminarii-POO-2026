#include<iostream>
#include<string>

using namespace std;

class Nota
{
	int nota;
	string curs;
public:
	Nota()
	{
		nota = 1;
		curs = "";
	}
	Nota(int nota, string curs)
	{
		this->nota = nota;
		this->curs = curs;
	}

	int getNota()
	{
		return this->nota;
	}


	string getCurs()
	{
		return this->curs;
	}
};

class Student
{
	char* nume;
	int anUniversitar;
	Nota* note;
	int nrNote;
public:
	Student(const char* nume, int anUniversitar, Nota* note, int nrNote) : nume(nullptr), note(nullptr), anUniversitar(1), nrNote(0)
	{
		setAnUniversitar(anUniversitar);
		setNume(nume);
		setNote(note, nrNote);
	}

	Student(const Student& copy) : nume(nullptr), note(nullptr), anUniversitar(1), nrNote(0)
	{
		setAnUniversitar(copy.anUniversitar);
		setNume(copy.nume);
		setNote(copy.note, copy.nrNote);
	}

	Student& operator=(const Student& copy)
	{
		if (this == &copy)
		{
			return *this;
		}

		setAnUniversitar(copy.anUniversitar);
		setNume(copy.nume);
		setNote(copy.note, copy.nrNote);

		return *this;

	}

	//bool operator!()
	//{
	//	float medie = getMedie();
	//	if (medie < 5)
	//	{
	//		return true;
	//	}
	//	else {
	//		return false;
	//	}
	//}

	// prefixata
	Student& operator++()
	{
		if (this->anUniversitar < 3)
		{
			this->anUniversitar = this->anUniversitar + 1;
		}

		return *this;
	}


	// postfixata
	Student operator++(int _)
	{
		Student copy = *this;
		if (this->anUniversitar < 3)
		{
			this->anUniversitar = this->anUniversitar + 1;
		}
		return copy;
	}


	void setAnUniversitar(int anUniversitar)
	{
		if (anUniversitar > 0)
			this->anUniversitar = anUniversitar;
		else this->anUniversitar = 1;
	}

	void setNume(const char* nume)
	{
		if (this->nume != nullptr)
		{
			delete[] this->nume;
			this->nume = nullptr;
		}

		if (nume != nullptr)
		{
			this->nume = new char[strlen(nume) + 1];
			strcpy_s(this->nume, strlen(nume) + 1, nume);
		}
		else {
			this->nume = nullptr;
		}
	}

	void setNote(Nota* note, int nrNote)
	{
		if (this->note != nullptr)
		{
			delete[] this->note;
			this->note = nullptr;
			this->nrNote = 0;
		}

		if (nrNote > 0 && note != nullptr)
		{
			this->note = new Nota[nrNote];
			this->nrNote = nrNote;
			for (int i = 0; i < nrNote; i++)
			{
				this->note[i] = note[i];
			}
		}
		else {
			this->note = nullptr;
			this->nrNote = 0;
		}
	}

	float getMedie()
	{
		if (this->note == nullptr || this->nrNote == 0)
		{
			return 1;
		}
		else
		{
			int sumaNote = 0;
			for (int i = 0; i < this->nrNote; i++)
			{
				sumaNote = sumaNote + this->note[i].getNota();
			}
			return (float)sumaNote / this->nrNote;
		}
	}

	int getAnuniversitar() {
		return this->anUniversitar;
	}

	void printDetails()
	{
		cout << this->nume << " in anul " << this->anUniversitar << endl;
		for (int i = 0; i < nrNote; i++)
		{
			cout << this->note[i].getCurs() << ": " << this->note[i].getNota() << endl;
		}
	}

	~Student()
	{
		if (nume != nullptr)
		{
			delete[] this->nume;
			this->nume = nullptr;
		}
		if (note != nullptr)
		{
			delete[] this->note;
			this->note = nullptr;
			this->nrNote = 0;
		}
	}
};


bool operator!(Student& student)
{
	float medie = student.getMedie();
	if (medie < 5)
	{
		return true;
	}
	else {
		return false;
	}
}

int main()
{
	Nota note[] = { Nota(10, "poo"), Nota(5, "micro") };
	Student s1("Ion", 2, note, 2);

	Student s2 = s1;

	Student s3("Gigel", 1, note, 2);

	s3 = s2;

	s3.printDetails();

	cout << s3.getMedie() << endl;

	if (!s3)
	{
		cout << "Studentul a picat anul universitar" << endl;
	}
	else {
		cout << "Studentul a trecut anul universitar" << endl;
	}

	int i = 0;
	int j = i++;
	cout << i << " " << j << endl;

	i = 0;
	j = 0;
	j = ++i;
	cout << i << " " << j << endl;

	Student s4 = s3++;
	Student s5 = ++s2;
	cout << s4.getAnuniversitar() << " " << s3.getAnuniversitar() << endl;
	cout << s5.getAnuniversitar() << " " << s2.getAnuniversitar() << endl;

	return 0;
}