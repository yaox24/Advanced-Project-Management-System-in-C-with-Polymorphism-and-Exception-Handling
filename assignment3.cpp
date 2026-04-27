#include <iostream>
#include <string>
#include <exception>

// ============================================================
// Q1: Custom Exception Classes
// ============================================================

// Base exception for this project management system
class ProjectException : public std::exception {
protected:
    std::string message;
public:
    ProjectException(const std::string& msg) : message(msg) {}
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
    virtual ~ProjectException() {}
};

// Thrown when a project ID cannot be found
class InvalidProjectException : public ProjectException {
public:
    InvalidProjectException(int projectId)
        : ProjectException("Invalid project ID: " + std::to_string(projectId)) {}
};

// Thrown when an array (projects, tasks, members) is full
class CapacityExceededException : public ProjectException {
public:
    CapacityExceededException(const std::string& description)
        : ProjectException("Capacity exceeded: " + description) {}
};

// Thrown when a task ID cannot be found in a project
class TaskNotFoundException : public ProjectException {
public:
    TaskNotFoundException(int taskId, int projectId)
        : ProjectException("Task ID " + std::to_string(taskId) +
                           " not found in project " + std::to_string(projectId)) {}
};

// Thrown when a member ID cannot be found
class MemberNotFoundException : public ProjectException {
public:
    MemberNotFoundException(int memberId)
        : ProjectException("Member ID " + std::to_string(memberId) + " not found") {}
};

// Thrown when an assignment cannot be completed
class AssignmentException : public ProjectException {
public:
    AssignmentException(const std::string& reason)
        : ProjectException("Assignment failed: " + reason) {}
};


// ============================================================
// Q5: BaseTeamMember Class
// (Similar to Assignment 2's TeamMember, renamed for polymorphism)
// ============================================================

class BaseTeamMember {
private:
    int         memberId;
    int         maxTasks;  // max number of tasks this member can handle
    std::string name;
    std::string role;

public:
    // Constructor
    BaseTeamMember(int memberId, const std::string& name,
                   const std::string& role, int maxTasks)
        : memberId(memberId), name(name), role(role), maxTasks(maxTasks) {}

    // Virtual destructor (no dynamic memory here, but needed for polymorphism)
    virtual ~BaseTeamMember() {}

    // Copy constructor
    BaseTeamMember(const BaseTeamMember& other)
        : memberId(other.memberId), name(other.name),
          role(other.role), maxTasks(other.maxTasks) {}

    // Display member info
    void display() const {
        std::cout << "  Member ID : " << memberId << "\n"
                  << "  Name      : " << name     << "\n"
                  << "  Role      : " << role     << "\n"
                  << "  Max Tasks : " << maxTasks << "\n";
    }

    int                getMemberId() const { return memberId; }
    const std::string& getName()     const { return name;     }
    int                getMaxTasks() const { return maxTasks; }
};


// ============================================================
// Q2: Base Task Class and Specialized Task Types
// ============================================================

// Base task – holds common fields shared by all task types
class Task {
private:
    int         taskId;
    int         priority;    // 1 = highest, 5 = lowest
    bool        isAssigned;  // whether a member has been assigned
    std::string description;
    std::string status;      // "To Do", "In Progress", "Completed"

public:
    // Constructor – calls setPriority so validation always runs
    Task(int taskId, const std::string& description,
         int priority, const std::string& status)
        : taskId(taskId), description(description),
          status(status), priority(1), isAssigned(false)
    {
        setPriority(priority);  // validates 1-5 instead of setting directly
    }

    // Virtual destructor so subclass destructors are called correctly
    virtual ~Task() {}

    // Update status string
    void updateStatus(const std::string& newStatus) {
        status = newStatus;
    }

    // Validate and set priority (must be 1-5)
    void setPriority(int p) {
        if (p < 1 || p > 5) {

            std::cout << "[Warning] Priority must be between 1 and 5. Ignoring.\n";
            return;
        }

        priority = p;
    }

    // Virtual display – subclasses will override this to add their own fields
    virtual void display() const {
        std::cout << "    Task ID     : " << taskId      << "\n"
                  << "    Description : " << description << "\n"
                  << "    Priority    : " << priority    << "\n"
                  << "    Status      : " << status      << "\n"
                  << "    Assigned    : " << (isAssigned ? "Yes" : "No") << "\n";
    }

    // Mark as assigned / unassigned
    void markAssigned()   { isAssigned = true;  }
    void markUnassigned() { isAssigned = false; }


    // Pure virtual clone – each subclass returns a deep copy of itself
    virtual Task* clone() const = 0;

    // Accessors
    int                getTaskId()        const { return taskId;    }
    const std::string& getStatus()        const { return status;    }
    int                getPriority()      const { return priority;  }
    bool               getAssignedStatus() const { return isAssigned; }
};


// DevelopmentTask – adds programming language info
class DevelopmentTask : public Task {
private:
    std::string programmingLanguage;  // e.g., "C++", "Python", "Java"

public:
    DevelopmentTask(int taskId, const std::string& description,
                    int priority, const std::string& status,
                    const std::string& programmingLanguage)
        : Task(taskId, description, priority, status),
          programmingLanguage(programmingLanguage) {}

    // Override display to also show the language
    void display() const override {
        Task::display();
        std::cout << "    Language    : " << programmingLanguage << "\n";
    }

    // Deep copy of this DevelopmentTask
    Task* clone() const override { return new DevelopmentTask(*this); }

    const std::string& getProgrammingLanguage() const { return programmingLanguage; }
};


// TestingTask – adds test type info
class TestingTask : public Task {
private:
    std::string testType;  // e.g., "Unit", "Integration", "System"

public:
    TestingTask(int taskId, const std::string& description,
                int priority, const std::string& status,
                const std::string& testType)
        : Task(taskId, description, priority, status),
          testType(testType) {}

    // Override display to also show the test type
    void display() const override {
        Task::display();
        std::cout << "    Test Type   : " << testType << "\n";
    }

    // Deep copy of this TestingTask
    Task* clone() const override { return new TestingTask(*this); }

    const std::string& getTestType() const { return testType; }
};


// DocumentationTask – adds document type info
class DocumentationTask : public Task {
private:
    std::string docType;  // e.g., "API", "User Guide", "Technical"

public:
    DocumentationTask(int taskId, const std::string& description,
                      int priority, const std::string& status,
                      const std::string& docType)
        : Task(taskId, description, priority, status),
          docType(docType) {}

    // Override display to also show the doc type
    void display() const override {
        Task::display();
        std::cout << "    Doc Type    : " << docType << "\n";
    }

    // Deep copy of this DocumentationTask
    Task* clone() const override { return new DocumentationTask(*this); }

    const std::string& getDocType() const { return docType; }
};


// ============================================================
// Q3: Budgeted Abstract Base Class (for Multiple Inheritance)
// ============================================================

class Budgeted {
protected:
    double budget;

public:
    Budgeted(double budget) : budget(budget) {}
    virtual ~Budgeted() {}

    // Subclasses must implement this to show their budget info
    virtual void displayBudget() const = 0;

    double getBudget() const         { return budget; }
    void   setBudget(double b)       { budget = b;    }
};


// ============================================================
// Q4: Base Project Class
// ============================================================

// Forward declaration so Project can reference BaseTeamMember in its methods

class Project {
private:
    int         projectId;
    int               numTasks;
    int               maxTasks;
    std::string projectName;
    Task**            tasks;           // owned array of task pointers
    BaseTeamMember**  taskAssignments; // one slot per task; who is assigned (not owned)

public:
    // Constructor –> allocates task and assignment arrays
    Project(int projectId, const std::string& projectName, int maxTasks)
        : projectId(projectId), projectName(projectName),
          numTasks(0), maxTasks(maxTasks)
    {
        tasks          = new Task*[maxTasks];
        taskAssignments = new BaseTeamMember*[maxTasks];

        for (int i = 0; i < maxTasks; i++) {
            tasks[i]           = nullptr;
            taskAssignments[i] = nullptr;
        }

    }

    // Virtual destructor –> project owns its tasks, so delete them here
    virtual ~Project() {

        for (int i = 0; i < numTasks; i++) {
            delete tasks[i];  // free each Task (calls virtual destructor)
        }

        delete[] tasks;
        delete[] taskAssignments;  // do NOT delete members; don't own them
    }

    // Copy constructor – deep copies tasks via clone() so each Project
    // owns independent Task objects. taskAssignments stays shallow
    // (Project does not own members, so we just copy the pointers).
    Project(const Project& other)
        : projectId(other.projectId), projectName(other.projectName),
          numTasks(other.numTasks), maxTasks(other.maxTasks)
    {
        tasks           = new Task*[maxTasks];
        taskAssignments = new BaseTeamMember*[maxTasks];

        for (int i = 0; i < maxTasks; i++) {
            tasks[i]           = nullptr;
            taskAssignments[i] = nullptr;
        }

        for (int i = 0; i < numTasks; i++) {
            tasks[i]           = other.tasks[i]->clone();  // deep copy via virtual clone()
            taskAssignments[i] = other.taskAssignments[i]; // shallow – we don't own members
        }
    }

    // Add a task to this project
    // Throws CapacityExceededException if the task array is full
    void addTask(Task* task) {

        if (numTasks >= maxTasks) {
            throw CapacityExceededException("Maximum number of tasks in project reached");
        }

        tasks[numTasks]          = task;
        taskAssignments[numTasks] = nullptr;
        numTasks++;
    }

    // Remove a task by ID. If not found, does nothing (task might not exist).
    void removeTask(int taskId) {

        int idx = -1;

        for (int i = 0; i < numTasks; i++) {

            if (tasks[i]->getTaskId() == taskId) {
                idx = i;
                break;
            }

        }

        if (idx == -1) return;

        delete tasks[idx];  // free the Task object

        // Shift everything left to fill the gap
        for (int i = idx; i < numTasks - 1; i++) {
            tasks[i]           = tasks[i + 1];
            taskAssignments[i] = taskAssignments[i + 1];
        }

        numTasks--;
        tasks[numTasks]           = nullptr;
        taskAssignments[numTasks] = nullptr;
    }

    // Find a task by ID. Returns pointer to it, or nullptr if not found.
    Task* findTask(int taskId) const {

        for (int i = 0; i < numTasks; i++) {

            if (tasks[i]->getTaskId() == taskId) {
                return tasks[i];
            }

        }

        return nullptr;
    }

    // Assign a task to a team member.
    // Throws TaskNotFoundException, MemberNotFoundException, AssignmentException.
    void assignTaskToMember(int taskId, int memberId,
                            BaseTeamMember** teamMembers, int numMembers)
    {
        // Find the task index inside this project
        int taskIdx = -1;

        for (int i = 0; i < numTasks; i++) {

            if (tasks[i]->getTaskId() == taskId) {

                taskIdx = i;
                break;
            }
        }
        if (taskIdx == -1) {
            throw TaskNotFoundException(taskId, projectId);
        }

        // Find member in the provided array
        BaseTeamMember* member = nullptr;

        for (int i = 0; i < numMembers; i++) {
            if (teamMembers[i]->getMemberId() == memberId) {
                member = teamMembers[i];
                break;
            }
        }

        if (member == nullptr) {
            throw MemberNotFoundException(memberId);
        }

        // Count how many tasks are already assigned to this member across ALL projects.
        tasks[taskIdx]->markAssigned();
        taskAssignments[taskIdx] = member;
    }

    // Get the member assigned to a task. Returns nullptr if unassigned.
    BaseTeamMember* getAssignedMember(int taskId) const {

        for (int i = 0; i < numTasks; i++) {
            if (tasks[i]->getTaskId() == taskId) {
                return taskAssignments[i];
            }
        }

        return nullptr;
    }

    // Display project info and all its tasks using polymorphism (virtual display)
    virtual void display() const {
        std::cout << "  Project ID  : " << projectId   << "\n"
                  << "  Name        : " << projectName << "\n"
                  << "  Tasks       : " << numTasks << "/" << maxTasks << "\n";

        for (int i = 0; i < numTasks; i++) {
            std::cout << "  --- Task ---\n";
            tasks[i]->display();  // polymorphic call – shows subclass-specific info
            BaseTeamMember* m = taskAssignments[i];
            std::cout << "    Assigned To : "
                      << (m ? m->getName() : "None") << "\n";
        }
    }

    // Accessors
    int                getProjectId()   const { return projectId;   }
    const std::string& getProjectName() const { return projectName; }
    int                getNumTasks()    const { return numTasks;    }

    // Expose raw arrays so ProjectManager can count assignments across projects
    Task**           getTasks()          const { return tasks;          }
    BaseTeamMember** getTaskAssignments() const { return taskAssignments; }
};


// ============================================================
// Q4 (continued): Specialized Project Classes – Multiple Inheritance
// ============================================================

// SoftwareProject inherits from BOTH Project and Budgeted
class SoftwareProject : public Project, public Budgeted {
private:
    std::string technologyStack;  // e.g., "Web", "Mobile", "Desktop"

public:
    SoftwareProject(int projectId, const std::string& projectName,
                    int maxTasks, double budget,
                    const std::string& technologyStack)
        : Project(projectId, projectName, maxTasks),
          Budgeted(budget),
          technologyStack(technologyStack) {}

    // Override display to also show budget and tech stack
    void display() const override {
        Project::display();
        std::cout << "  Type        : Software Project\n"
                  << "  Tech Stack  : " << technologyStack << "\n";
        displayBudget();
    }

    // Implement the pure virtual from Budgeted
    void displayBudget() const override {
        std::cout << "  Budget      : $" << budget << "\n";
    }

    const std::string& getTechnologyStack() const { return technologyStack; }
};


// ResearchProject inherits from BOTH Project and Budgeted
class ResearchProject : public Project, public Budgeted {
private:
    std::string researchArea;  // e.g., "AI", "Security", "Performance"

public:
    ResearchProject(int projectId, const std::string& projectName,
                    int maxTasks, double budget,
                    const std::string& researchArea)
        : Project(projectId, projectName, maxTasks),
          Budgeted(budget),
          researchArea(researchArea) {}

    // Override display to also show budget and research area
    void display() const override {
        Project::display();
        std::cout << "  Type        : Research Project\n"
                  << "  Research    : " << researchArea << "\n";
        displayBudget();
    }

    // Implement the pure virtual from Budgeted
    void displayBudget() const override {
        std::cout << "  Budget      : $" << budget << "\n";
    }

    const std::string& getResearchArea() const { return researchArea; }
};


// ============================================================
// Q6: ProjectManager Class
// ============================================================

class ProjectManager {
private:
    Project**        projects;     // array of project pointers (owned)
    int              numProjects;
    int              maxProjects;

    BaseTeamMember** teamMembers;  // array of member pointers (owned)
    int              numMembers;
    int              maxMembers;

    // Helper: find a project by ID. Returns its index, or -1 if not found.
    int findProjectIndex(int projectId) const {
        for (int i = 0; i < numProjects; i++) {
            if (projects[i]->getProjectId() == projectId) {
                return i;
            }
        }
        return -1;
    }

    // Helper: find a member by ID. Returns its index, or -1 if not found.
    int findMemberIndex(int memberId) const {
        for (int i = 0; i < numMembers; i++) {
            if (teamMembers[i]->getMemberId() == memberId) {
                return i;
            }
        }
        return -1;
    }

    // Count how many tasks across ALL projects are assigned to a given member
    int countAssignedTasks(int memberId) const {

        int count = 0;

        for (int p = 0; p < numProjects; p++) {
            int n = projects[p]->getNumTasks();
            BaseTeamMember** assignments = projects[p]->getTaskAssignments();

            for (int i = 0; i < n; i++) {
                if (assignments[i] != nullptr &&
                    assignments[i]->getMemberId() == memberId) {
                    count++;
                }
            }

        }
        return count;
    }

public:
    // Constructor – matches the sample main: ProjectManager(maxProjects, maxMembers)
    ProjectManager(int maxProjects, int maxMembers)
        : numProjects(0), maxProjects(maxProjects),
          numMembers(0),  maxMembers(maxMembers)
    {
        projects    = new Project*[maxProjects];
        teamMembers = new BaseTeamMember*[maxMembers];

        for (int i = 0; i < maxProjects; i++) projects[i]    = nullptr;
        for (int i = 0; i < maxMembers;  i++) teamMembers[i] = nullptr;
    }

    // Destructor – delete all owned projects and members
    ~ProjectManager() {
        for (int i = 0; i < numProjects; i++) delete projects[i];
        for (int i = 0; i < numMembers;  i++) delete teamMembers[i];
        delete[] projects;
        delete[] teamMembers;
    }

    // Add a project. Takes ownership of the pointer.
    // Throws CapacityExceededException if the manager is full.
    void createProject(Project* project) {

        if (numProjects >= maxProjects) {
            delete project;  // avoid leak before throwing
            throw CapacityExceededException("Maximum number of projects reached");
        }
        projects[numProjects++] = project;
    }

    // Add a team member. Takes ownership of the pointer.
    // Throws CapacityExceededException if the manager is full.
    void addTeamMember(BaseTeamMember* member) {

        if (numMembers >= maxMembers) {
            delete member;  // avoid leak before throwing
            throw CapacityExceededException("Maximum number of members reached");
        }
        teamMembers[numMembers++] = member;
    }

    // Assign a task in a project to a team member.
    // Throws InvalidProjectException, TaskNotFoundException,
    //        MemberNotFoundException, or AssignmentException.
    void assignTaskToMember(int projectId, int taskId, int memberId) {
        // Validate project
        int projIdx = findProjectIndex(projectId);
        if (projIdx == -1) {
            throw InvalidProjectException(projectId);
        }

        // Validate member exists at manager level before going into the project
        int memIdx = findMemberIndex(memberId);
        if (memIdx == -1) {
            throw MemberNotFoundException(memberId);
        }

        // Check member capacity across all projects
        BaseTeamMember* member = teamMembers[memIdx];
        int assigned = countAssignedTasks(memberId);

        if (assigned >= member->getMaxTasks()) {

            throw AssignmentException(
                "Member " + std::to_string(memberId) +
                " is at maximum capacity (" +
                std::to_string(member->getMaxTasks()) + " tasks)");
        }

        // Delegate to the project (which checks for TaskNotFoundException)
        projects[projIdx]->assignTaskToMember(taskId, memberId,
                                              teamMembers, numMembers);
    }

    // Get the member assigned to a task in a project.
    // Throws InvalidProjectException or TaskNotFoundException.
    BaseTeamMember* getAssignedMember(int projectId, int taskId) {

        int projIdx = findProjectIndex(projectId);
        Task* task = projects[projIdx]->findTask(taskId);

        if (projIdx == -1) {
            throw InvalidProjectException(projectId);
        }


        if (task == nullptr) {
            throw TaskNotFoundException(taskId, projectId);
        }

        return projects[projIdx]->getAssignedMember(taskId);
    }

    // Find a project by ID. Returns its pointer, or nullptr if not found.
    Project* findProject(int projectId) const {

        int idx = findProjectIndex(projectId);

        return (idx == -1) ? nullptr : projects[idx];
    }

    // Display all projects and their tasks using polymorphism
    void displayAllProjects() const {
        if (numProjects == 0) {
            std::cout << "  (no projects)\n";
            return;
        }

        for (int i = 0; i < numProjects; i++) {
            std::cout << "-----------------------------\n";
            projects[i]->display();  // virtual call – SoftwareProject or ResearchProject
            std::cout << "\n";
        }
    }

    // Display all team members and every task assigned to each of them
    void displayTeamMembers() const {
        if (numMembers == 0) {
            std::cout << "  (no team members)\n";
            return;
        }

        for (int m = 0; m < numMembers; m++) {
            teamMembers[m]->display();

            // Walk all projects and tasks to find ones assigned to this member
            bool hasAny = false;

            for (int p = 0; p < numProjects; p++) {
                int n                    = projects[p]->getNumTasks();
                Task**           tasks   = projects[p]->getTasks();
                BaseTeamMember** assigns = projects[p]->getTaskAssignments();

                for (int i = 0; i < n; i++) {
                    if (assigns[i] != nullptr &&
                        assigns[i]->getMemberId() == teamMembers[m]->getMemberId())
                    {
                        if (!hasAny) {
                            std::cout << "  Assigned Tasks:\n";
                            hasAny = true;
                        }
                        tasks[i]->display();  // virtual call – shows subclass-specific info
                        std::cout << "\n";
                    }
                }
            }

            if (!hasAny) {
                std::cout << "  Assigned Tasks: (none)\n";
            }

            std::cout << "\n";
        }
    }

    // Display all tasks in a project that match the given status.
    // Throws InvalidProjectException if the project doesn't exist.
    void displayTasksByStatus(int projectId, const std::string& status) const {
        int projIdx = findProjectIndex(projectId);
        bool found = false;

        if (projIdx == -1) {
            throw InvalidProjectException(projectId);
        }

        Project* proj = projects[projIdx];
        int n = proj->getNumTasks();
        Task** tasks = proj->getTasks();
        BaseTeamMember** assignments = proj->getTaskAssignments();

        for (int i = 0; i < n; i++) {

            if (tasks[i]->getStatus() == status) {
                found = true;
                tasks[i]->display();
                BaseTeamMember* m = assignments[i];
                std::cout << "    Assigned To : "
                          << (m ? m->getName() : "None") << "\n";
                std::cout << "\n";
            }
        }
        
        if (!found) {
            std::cout << "  (no tasks with status '" << status
                      << "' in project " << projectId << ")\n";
        }
    }
};


// ============================================================
// main – Sample test function from Assignment 3 (kept intact)
// ============================================================

int main() {
    try {
        ProjectManager manager(5, 10);  // Max 5 projects, 10 team members

        // Add team members
        manager.addTeamMember(new BaseTeamMember(101, "Alice Chen",  "Developer", 5));
        manager.addTeamMember(new BaseTeamMember(102, "Bob Wilson",  "Tester",    3));
        manager.addTeamMember(new BaseTeamMember(103, "Carol Davis", "Manager",  10));

        // Create specialized projects (with budgets)
        manager.createProject(new SoftwareProject(1, "Website Redesign", 10, 50000.0, "Web"));
        manager.createProject(new ResearchProject(2, "AI Research",      15, 100000.0, "AI"));
        manager.createProject(new SoftwareProject(3, "Mobile App",       20, 75000.0, "Mobile"));

        // Create specialized tasks in projects
        Project* proj1 = manager.findProject(1);
        if (proj1) {
            proj1->addTask(new DevelopmentTask(1001, "Implement login system", 1, "To Do",      "C++"));
            proj1->addTask(new TestingTask    (1002, "Test authentication",    2, "In Progress", "Unit"));
            proj1->addTask(new DocumentationTask(1003, "Write API docs",       3, "To Do",      "API"));
        }

        Project* proj2 = manager.findProject(2);
        if (proj2) {
            proj2->addTask(new DevelopmentTask(2001, "Build ML model",       1, "In Progress", "Python"));
            proj2->addTask(new TestingTask    (2002, "Validate model accuracy", 2, "To Do",    "Integration"));
        }

        // Assign tasks to team members
        manager.assignTaskToMember(1, 1001, 101);  // Assign development task to Alice
        manager.assignTaskToMember(1, 1002, 102);  // Assign testing task to Bob
        manager.assignTaskToMember(2, 2001, 101);  // Assign ML task to Alice

        // Display system state
        std::cout << "=== All Projects ===" << std::endl;
        manager.displayAllProjects();

        std::cout << "\n=== Team Members ===" << std::endl;
        manager.displayTeamMembers();

        // Demonstrate exception handling
        std::cout << "\n=== Testing Exception Handling ===" << std::endl;

        try {
            manager.assignTaskToMember(999, 1001, 101);  // Invalid project
        } catch (const InvalidProjectException& e) {
            std::cout << "Caught exception: " << e.what() << std::endl;
        }

        try {
            manager.assignTaskToMember(1, 9999, 101);  // Invalid task
        } catch (const TaskNotFoundException& e) {
            std::cout << "Caught exception: " << e.what() << std::endl;
        }

        try {
            manager.assignTaskToMember(1, 1001, 999);  // Invalid member
        } catch (const MemberNotFoundException& e) {
            std::cout << "Caught exception: " << e.what() << std::endl;
        }

        // Extra test: exceed Bob's capacity (max 3 tasks)
        // Bob already has 1 task. Add 2 more, then try a 4th.
        Project* proj3 = manager.findProject(3);
        if (proj3) {
            proj3->addTask(new TestingTask(3001, "UI smoke test",         1, "To Do", "System"));
            proj3->addTask(new TestingTask(3002, "Regression test",       2, "To Do", "System"));
            proj3->addTask(new TestingTask(3003, "Performance test",      3, "To Do", "System"));
        }
        manager.assignTaskToMember(3, 3001, 102);  // Bob's 2nd task
        manager.assignTaskToMember(3, 3002, 102);  // Bob's 3rd task (at max)

        try {
            manager.assignTaskToMember(3, 3003, 102);  // Should throw – Bob is full
        } catch (const AssignmentException& e) {
            std::cout << "Caught exception: " << e.what() << std::endl;
        }

        // Extra test: displayTasksByStatus for project 1
        std::cout << "\n=== Tasks 'To Do' in Project 1 ===" << std::endl;
        manager.displayTasksByStatus(1, "To Do");

        // Extra test: displayTasksByStatus with invalid project
        try {
            manager.displayTasksByStatus(999, "To Do");
        } catch (const InvalidProjectException& e) {
            std::cout << "Caught exception: " << e.what() << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
