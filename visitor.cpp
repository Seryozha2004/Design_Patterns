#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Cat;
class Dog;

class IVisitor
{
public:
	virtual void visit(Cat& cat) = 0;
	virtual void visit(Dog& dog) = 0;
	virtual ~IVisitor() {}
};

class Animal
{
protected:
	string m_name;
public:
	Animal(string name) : m_name(name) {}
	virtual ~Animal() {}
	virtual void accept(IVisitor& visitor) = 0;
	virtual string makeNoise() const = 0;
	string getName() const { return m_name; }
};

class Cat : public Animal
{
public:
	Cat(string name) : Animal(name) {}
	string makeNoise() const override { return "Meow"; }
	void accept(IVisitor& visitor) override
	{
		visitor.visit(*this);
	}
};

class Dog : public Animal
{
public:
	Dog(string name) : Animal(name) {}
	string makeNoise() const override { return "Woof"; }
	void accept(IVisitor& visitor) override
	{
		visitor.visit(*this);
	}
};

class YellowVisitor : public IVisitor
{
public:
	void visit(Cat& cat) override
	{
		cout<<"\033[33m"<<cat.getName()<<" says "<<cat.makeNoise()<<"\033[0m"<<endl;
	}
	void visit(Dog& dog) override
	{
		cout<<"\033[33m"<<dog.getName()<<" says "<<dog.makeNoise()<<"\033[0m"<<endl;
	}
};

class BlueVisitor : public IVisitor
{
public:
	void visit(Cat& cat) override
	{
		cout<<"\033[34m"<<cat.getName()<<" says "<<cat.makeNoise()<<"\033[0m"<<endl;
	}
	void visit(Dog& dog) override
	{
		cout<<"\033[34m"<<dog.getName()<<" says "<<dog.makeNoise()<<"\033[0m"<<endl;
	}
};

int main()
{
	vector<Animal*> animals;
	Animal* cat = new Cat("Murka");
	Animal* dog = new Dog("Jeko");
	animals.push_back(cat);
	animals.push_back(dog);
	YellowVisitor yellow;
	BlueVisitor blue;
	cout<<"---Yellow Visitor---\n";
	for(Animal* a : animals)
	{
		a->accept(yellow);
	}
	cout<<"\n---Blue Visitor---\n";
	for(Animal* a : animals)
	{
		a->accept(blue);
	}
	for(Animal* a : animals)
	{
		delete a;
	}
	return 0;
}
