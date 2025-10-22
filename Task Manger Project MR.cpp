#include <iostream>
#include <string>
using namespace std;

// اي تاسك ليها مجموعة من الخصائص كده ف هنجمعهم ف كلاس

class Task
{
public:
	// Attributes 
	string description;   // اسم التاسك 
	bool is_done;        // اكتملت ولا لا
	int priority;        // اولويتها 

	// Constructor 

	Task(string desc , int p)
	{
		description = desc;
		is_done = false;
		priority = p;

	}

};

// فكرة البروجيكت مبنيه علي اللينكد ليست اللي هي عبارة عن نودز
// كل نود تحمل حاجتين : التاسك (بيمثل الداتا ) , و بيونتر بيشاور علي النود التاليه
class node
{
public :

	Task* task;    // كل نود تحتوي علي تاسك
	node* next;    // بوبينتر للنود التالية


	// Constructor 
	node(Task* t = nullptr)  // عملت اوبجيكت فاضي من كلاس التاسك
	{
		task = t;             //attribute ساويته بال
		next = nullptr;

	}

};


// محتاجين استاك نخزن فيه اخر عمليه بحيث اقدر اتراجع عنها undo علشان فكرة ال
// LIFO
// نعمل كلاس يسجل نوع العمليه و وصفها

class Action
{
public :
	string Operation_type;  // Add , Delete , Complete
	string desc;            // اسم التاسك
	int priority;


  // Constructor 

	Action(string t = "", string d = "", int p = 0)
	{
		Operation_type = t;
		desc = d;
		priority = p;
	}

};

// Stack 
//  (اخر حاجه نفذتها) action عباره عن نود فيها حاجتين : ال  
// بوبينتر يشاور علي النود اللي بعدها
// الفانكشنز بتاع الاستاك 

class Stack
{
	struct NodeAct
	{
		Action action;    //  اوبجيكت من الكلاس الخاص بتسجيل اخر اوبريشن و بياناتها
		NodeAct* next;    //nodeAct بوبنتر بيشاور علي النود التانيه من نوع 

	};

	// التوب بتاع الاستاك
	
	NodeAct* top = NULL;

	// stack functions 
public :
	// هيضيف اخر عملية عملتها و اسمها 

	void push(Action a)  // بتاخد براميتر من نوع اكشن اللي فيه اسم العمليه و وصفها
	{
		NodeAct* new_node = new NodeAct; // نعمل نود فاضية
		new_node->action = a;
		new_node->next = top;     // بضيف ف الاول و دي فكرة الاستاك
		top = new_node;           // اخلي التوب واقف عليها

    }

	// مسح اخر اوبريشن
	//action لما امسحها هترجع معلوماتها اذن من نوع 

	Action pop()
	{
		if (top == NULL)
		{
		   cout << "No actions to undo.\n";
		   return{};
		}
		else
		{
			Action a = top->action;  // خزنت معلومات اخر عملية ف فارايبل من نوع اكشن
			NodeAct* temp = top;   // بوبينر موقت بيشاور علي التوب بردو
			top = top->next;   // احرك التوب
			delete temp;
			return a;
		}

	}
	 
	bool isEmpty()
	{
		return top == NULL;
	}

	// Destrouctor 
	~Stack()
	{
		while (!(isEmpty()))
		{
			pop();
		}

	}
	
};

// linkedlist
class TaskManager
{
	// attributes
	node* head;       // بوبينتر لاول نود
	Stack UndoStack;  // لتخزين اخر اوبريشن 
	int count;        // يعد المهام

public :
	// constructor 
	TaskManager()
	{
		head = NULL; 
		count = 0;
	}

	// Add a new task 

	void AddTask(string desc, int priority, bool record = true)
	{
		Task* newTask = new Task(desc, priority);
		node* newNode = new node(newTask);

		if (head == NULL)
		{
			head = newNode;
		}
		else
		{
			node* temp = head;
			while (temp->next != NULL)
			{
				temp = temp->next;  
			}
			temp->next = newNode;

		}

		if (record)
			UndoStack.push(Action("Add", desc, priority));

		count++;
		cout << "Task added successfully!\n";


	}

	void ViewTasks()
	{
		if (head == NULL) 
		{
			cout << "No tasks yet.\n";
			return;
		}

		cout << "\nYour Tasks:\n";

		node* temp = head; 
		while (temp != NULL)
		{
			cout << "- " << temp->task->description
			     << " (Priority: " << temp->task->priority << ") "
				<< (temp->task->is_done ? "[Done]" : "[X]") << endl;

			temp = temp->next;

		}


	}

	void MarkComplete(string desc, bool record = true)
	{
		node* temp = head; 

		while (temp != NULL)
		{
			if (temp->task->description == desc)
			{
				temp->task->is_done = true;
				cout << "Task marked as complete.\n";
				if (record)
					UndoStack.push(Action("Complete", desc, temp->task->priority));
				return;
			}
			temp = temp->next;
		}
		cout << "Task not found.\n";
	}


	void DeleteTask(string desc, bool record = true)
	{

		if (head == NULL) 
		{
			cout << "No tasks to delete.\n";
			return;
		}

		node* cur = head;
		node* prev = nullptr;

		while (cur != NULL && cur->task->description != desc)
		{
			prev = cur;
			cur = cur->next;
		}
		if (cur == NULL)
		{
			cout << "Task not found.\n";
			return;
		}
		if (prev == NULL)
			head = cur->next;
		else
			prev->next = cur->next;


		if (record)
			UndoStack.push(Action("Delete", desc, cur->task->priority));

		delete cur->task;
		delete cur;
		count--;

		cout << "Task deleted successfully.\n";



	}


	// التراجع عن اخر عملية

	void Undo()
	{
		if (UndoStack.isEmpty())  // لو الاستاك فاضي
		{
			cout << "No actions to undo.\n";
			return;

		}

		Action last_Operation = UndoStack.pop();     // البوب هيرجع اخر عملية تمت ونخزنها ف متغير من نوع اكشن علشان فيه بياناتها

		if (last_Operation.Operation_type == "Add")
		{
			DeleteTask(last_Operation.desc, false);
			cout << "Undo Add: removed \"" << last_Operation.desc << "\"\n";
		}
		else if (last_Operation.Operation_type == "Delete") 
		{
			AddTask(last_Operation.desc, last_Operation.priority, false);
			cout << "Undo Delete: restored \"" << last_Operation.desc << "\"\n";
		}
		else if (last_Operation.Operation_type == "Complete") 
		{
			node* temp = head;
			while (temp->next != NULL)
			{
				if (temp->task->description == last_Operation.desc)
				{
					temp->task->is_done = false;
					cout << "Undo Complete: marked \"" << last_Operation.desc << "\" as not done.\n";
					return;
				}
				temp = temp->next;
			}


		}


	}

	// Destructor
	~TaskManager() 
	{
		node* temp;
		while (head != NULL) 
		{
			temp = head;
			head = head->next;
			delete temp->task;
			delete temp;
		}
	}
		
};

int main() {
	TaskManager manager;  // اوبجيكت من الكلاس
	int choice;

	while (true)  // هكرر اللوب طول ما اليوزر مطلبش خروج
	{
		cout << "\n=============================\n";
		cout << "       TASK MANAGER\n";
		cout << "=============================\n";
		cout << "1. Add a new task\n";
		cout << "2. View all tasks\n";
		cout << "3. Mark a task as complete\n";
		cout << "4. Delete a task\n";
		cout << "5. Undo last action\n";
		cout << "6. Exit\n";
		cout << "-----------------------------\n";
		cout << "Enter your choice: ";
		cin >> choice;

		if (choice == 6) {
			cout << "End of program!\n";
			break;
		}

		string desc;
		int priority;

		switch (choice) {
		case 1:
			cin.ignore();
			cout << "Enter task description: ";
			getline(cin, desc);
			cout << "Enter priority (1–5): ";
			cin >> priority;
			manager.AddTask(desc, priority);
			break;

		case 2:
			manager.ViewTasks();
			break;

		case 3:
			cin.ignore();
			cout << "Enter task description: ";
			getline(cin, desc);
			manager.MarkComplete(desc);
			break;

		case 4:
			cin.ignore();
			cout << "Enter task description: ";
			getline(cin, desc);
			manager.DeleteTask(desc);
			break;

		case 5:
			manager.Undo();
			break;

		default:
			cout << "Invalid choice.\n";
		}
	}
}