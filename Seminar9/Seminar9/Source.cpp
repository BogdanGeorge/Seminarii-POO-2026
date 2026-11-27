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

	Nota& operator[](int index)
	{
		if (index >= 0 && index < nrNote)
		{
			return note[index];
		}
		else
		{
			throw exception("Indexul este invalid");
		}
	}

	Student operator+(Student s)
	{
		Student copy = *this;
		if (this->note != nullptr && s.note != nullptr)
		{
			delete[] copy.note;
			copy.note = nullptr;
			copy.note = new Nota[this->nrNote + s.nrNote];
			copy.nrNote = this->nrNote + s.nrNote;
			for (int i = 0; i < this->nrNote; i++)
				copy[i] = this->note[i];
			for (int i = 0; i < s.nrNote; i++)
				copy[this->nrNote + i] = s.note[i];

		}

		return copy;
	}

	Student operator+(Nota n)
	{
		Student copy = *this;
		if (this->note != nullptr)
		{
			delete[] copy.note;
			copy.note = nullptr;
			copy.note = new Nota[this->nrNote + 1];

			copy.nrNote = this->nrNote + 1;
			for (int i = 0; i < this->nrNote; i++)
			{
				copy.note[i] = this->note[i];
			}
			copy.note[copy.nrNote - 1] = n;
		}
		else
		{
			copy.nrNote = 1;
			copy.note = new Nota[1];
			copy.note[0] = n;
		}

		return copy;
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

	friend Student operator+(Nota n, const Student& s);
	friend ostream& operator<<(ostream& out, const Student& s);
	friend istream& operator>>(istream& in, Student& s);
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

Student operator+(Nota n, const Student& s)
{
	Student copy = s;
	if (s.note != nullptr)
	{
		delete[] copy.note;
		copy.note = nullptr;
		copy.note = new Nota[s.nrNote + 1];
		copy.nrNote = s.nrNote + 1;
		for (int i = 0; i < s.nrNote; i++)
		{
			copy[i] = s.note[i];
		}
		copy.note[copy.nrNote - 1] = n;
	}
	else
	{
		copy.note = new Nota[1];
		copy.note[0] = n;
		copy.nrNote = 1;
	}

	return copy;
}


ostream& operator<<(ostream& out, const Student& s)
{
	out << s.nume << " in anul " << s.anUniversitar << endl;
	for (int i = 0; i < s.nrNote; i++)
	{
		out << s.note[i].getCurs() << ": " << s.note[i].getNota() << endl;
	}

	return out;
}


istream& operator>>(istream& in, Student& s)
{
	cout << "Introduceti numele studentului: ";
	if (s.nume != nullptr)
	{
		delete[] s.nume;
		s.nume = nullptr;
	}
	string numele;
	in >> numele;
	s.nume = new char[numele.length() + 1];
	strcpy_s(s.nume, numele.length() + 1, numele.c_str());
	cout << "Introduceti numarul notelor: ";
	int nrNote;
	in >> nrNote;

	if (nrNote > 0)
	{
		s.nrNote = nrNote;
		if (s.note != nullptr)
		{
			delete[] s.note;
			s.note = nullptr;
		}
		s.note = new Nota[s.nrNote];
		for (int i = 0; i < s.nrNote; i++)
		{
			cout << "Numele cursului: ";
			string numeCurs;
			in >> numeCurs;
			cout << "Nota: ";
			int notaCurs;
			in >> notaCurs;
			s.note[i] = Nota(notaCurs, numeCurs);
		}
	}
	else 
	{
		if (s.note != nullptr)
		{
			delete[] s.note;
			s.note = nullptr;
			s.nrNote = 0;
		}
	}

	return in;
}

int main()
{
	Nota note[] = { Nota(10, "poo"), Nota(5, "micro") };
	Student s1("Ion", 2, note, 2);


	try {

		s1[0] = Nota(7, "Matematica");

		Nota n = s1[0];
		cout << n.getCurs() << " " << n.getNota() << endl;

		Nota invalid = s1[3];
		cout << invalid.getCurs() << " " << invalid.getNota() << endl;
	}
	catch (exception ex)
	{
		cout << ex.what() << endl;
	}

	Student s2("Gigel", 2, note, 2);
	Student s3 = s1 + s2;
	s3.printDetails();


	cout << "----------------------" << endl;

	Student s4 = s3 + Nota(7, "Statistica");


	Student s5 = Nota(6, "Macroeconomie") + s4;

	cout << s5 << endl << s4;


	cin >> s5;

	cout << "-----------------------" << endl;

	cout << s5;


	return 0;
}