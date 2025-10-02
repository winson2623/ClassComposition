#include<iostream>
using namespace std;

//-----------------------Class Composition----------------------------
//answers "has a?" for example hungry nerd has a brain and stomach

class Brain {
public:
	Brain() { myIQ = 100; }
	Brain(int startIQ) { 
		myIQ = startIQ;
		myIQ += 20;	//why does this work but not void think()??
		cout << myIQ << endl;
	}
	~Brain() { cout << "Stroke\n"; }
	void think() { myIQ += 10; }
private:
	int myIQ;
};

class Stomach {
public:
	Stomach(int startGas) {
		myGas = startGas;
		cout << myGas << endl;
	}
	~Stomach() { cout << "Fart\n"; }
	void eat() { myGas++; }

private:
	int myGas;
};

class HungryNerd {
public:
	HungryNerd(int startingGas)	
		:myBelly(startingGas), myBrain(150)
	{
		
		myBelly.eat();
		myBrain.think();
	}
private:
	Stomach myBelly;
	Brain myBrain;
};

//--------------------------inheritance--------------------------
//answers "is a?" for example a shielded robot is a kind of robot
class Robot {
public:
	//initializer list
	Robot(int num) { number = num; }

	void setX(int newX) { m_x = newX; }
	int getX() { return (m_x); }
	void setY(int newX) { m_y = newX; }
	int getY() { return (m_y); }

	//INHERITANCE SPECIALIZATION/OVERRIDING
	//virtual in inheritance is essentially commenting, not require but good practice
	virtual void fixing() { cout << "fixing damages" << endl; }

protected: //INHERITANCE REUSE
	void chargeBattery() { cout << "charging" << endl; }

private:
	int m_x, m_y;
	int number;
};

class ShieldedRobot : public Robot{ //ShieldedRobot is derived class, Robot is base class
public:
	//initializer list
	ShieldedRobot(int num) : Robot(num){}

	void setShield(int s) { 
		m_shield = s; 
		//INHERITANCE REUSE
		chargeBattery();//can only access public and protected not private of base class
	}
	//INHERITANCE EXTENSION
	void throwShield(){} //the base class knows nothing about this function

	//INHERITANCE SPECIALIZATION/OVERRIDING
	//virtual in inheritance is essentially commenting, not require but good practice
	virtual void fixing() { cout << "fixing shield" << endl; }

	void fixbody() {	//runs fixing function from base class Robot
		Robot::fixing();
	}

private:
	int m_shield;
};


//public member everyone can access
//private member only the class itself can access
//protected member everyone in the family can access

int main() {
	//HungryNerd winston(75);

	ShieldedRobot clanker;
	clanker.setX(5);
	clanker.setShield(10);

	Robot droid;
	droid.fixing();//runs robot fixing function
	clanker.fixing();//runs shielded robot fixing function, overriding it
	
	//these two does the same, runs fixing function from base class Robot
	clanker.fixbody();
	clanker.Robot::fixing();
}