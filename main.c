#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define PASS 60

// 学生信息结构体（整合两版字段，新增语文/英语）
typedef struct Student
{
    char name[30];
    char id[30];
    char className[30];
    int chinese;
    int math;
    int english;
    int c;
    struct Student *next;
} Student;

// 用户信息结构体（整合权限、学号字段）
typedef struct
{
    char username[30];
    char password[30];
    int role;       // 1-学生 2-教师 3-管理员
    char id[30];    // 关联学号/工号
} User;

// 成绩申诉结构体
typedef struct
{
    char student[30];
    char reason[200];
    int status;     // 0-未处理 1-已处理
} Appeal;

// 全局变量
Student *stuHead = NULL;   // 学生链表头节点
char currentUser[30];      // 当前登录用户名

// 工具函数：安全输入整数（指定范围）
int inputInt(int min, int max)
{
    int x;
    while (1)
    {
        if (scanf("%d", &x) != 1)
        {
            while (getchar() != '\n'); // 清空输入缓冲区
            printf("输入非法，请重新输入: ");
            continue;
        }
        if (x < min || x > max)
        {
            printf("输入范围错误(%d-%d)，请重新输入: ", min, max);
            continue;
        }
        return x;
    }
}

// 工具函数：输入成绩（0-100）
int inputScore()
{
    return inputInt(0, 100);
}

// 工具函数：按回车继续
void pressEnter()
{
    printf("\n按回车继续...");
    getchar();
    getchar();
}

// 工具函数：打印分隔线
void printLine()
{
    printf("=============================================\n");
}

// ====================== 学生信息管理核心功能 ======================
// 创建单个学生节点
Student *createStudent()
{
    Student *s = (Student *)malloc(sizeof(Student));
    if (!s)
    {
        printf("内存分配失败！\n");
        exit(1);
    }

    printf("请输入学生姓名: ");
    scanf("%s", s->name);
    printf("请输入学生学号: ");
    scanf("%s", s->id);
    printf("请输入学生班级: ");
    scanf("%s", s->className);
    printf("请输入语文成绩: ");
    s->chinese = inputScore();
    printf("请输入数学成绩: ");
    s->math = inputScore();
    printf("请输入英语成绩: ");
    s->english = inputScore();
    printf("请输入C语言成绩: ");
    s->c = inputScore();

    s->next = NULL;
    return s;
}

// 批量添加学生
void addStudent()
{
    int n;
    printf("请输入要添加的学生数量(1-50): ");
    n = inputInt(1, 50);

    for (int i = 0; i < n; i++)
    {
        printf("\n----- 输入第%d个学生信息 -----\n", i + 1);
        Student *s = createStudent();

        // 插入链表尾部
        if (stuHead == NULL)
        {
            stuHead = s;
        }
        else
        {
            Student *p = stuHead;
            while (p->next)
                p = p->next;
            p->next = s;
        }
    }
    printf("\n✅ 学生信息添加完成！\n");
    pressEnter();
}

// 根据姓名查找学生
Student *findStudentByName(char *name)
{
    Student *p = stuHead;
    while (p)
    {
        if (strcmp(p->name, name) == 0)
            return p;
        p = p->next;
    }
    return NULL;
}

// 根据用户名（学生）查找自身信息
Student *findStudentByUsername(char *username)
{
    Student *p = stuHead;
    while (p)
    {
        if (strcmp(p->name, username) == 0)
            return p;
        p = p->next;
    }
    return NULL;
}

// 查询学生信息（按姓名）
void searchStudent()
{
    char name[30];
    printf("请输入要查询的学生姓名: ");
    scanf("%s", name);

    Student *s = findStudentByName(name);
    if (!s)
    {
        printf("❌ 未找到该学生！\n");
        pressEnter();
        return;
    }

    printLine();
    printf("📚 学生信息查询结果\n");
    printLine();
    printf("姓名: %s\n", s->name);
    printf("学号: %s\n", s->id);
    printf("班级: %s\n", s->className);
    printf("语文: %d\n", s->chinese);
    printf("数学: %d\n", s->math);
    printf("英语: %d\n", s->english);
    printf("C语言: %d\n", s->c);
    printf("总分: %d\n", s->chinese + s->math + s->english + s->c);
    printLine();
    pressEnter();
}

// 删除学生（按姓名）
void deleteStudent()
{
    char name[30];
    printf("请输入要删除的学生姓名: ");
    scanf("%s", name);

    Student *p = stuHead;
    Student *prev = NULL;

    while (p)
    {
        if (strcmp(p->name, name) == 0)
        {
            // 调整链表指针
            if (prev == NULL)
                stuHead = p->next;
            else
                prev->next = p->next;

            free(p);
            printf("✅ 学生<%s>信息删除成功！\n", name);
            pressEnter();
            return;
        }
        prev = p;
        p = p->next;
    }

    printf("❌ 未找到该学生，删除失败！\n");
    pressEnter();
}

// 修改学生成绩
void modifyStudent()
{
    char name[30];
    printf("请输入要修改成绩的学生姓名: ");
    scanf("%s", name);

    Student *s = findStudentByName(name);
    if (!s)
    {
        printf("❌ 未找到该学生！\n");
        pressEnter();
        return;
    }

    printf("\n----- 重新输入<%s>的成绩 -----\n", name);
    printf("语文: ");
    s->chinese = inputScore();
    printf("数学: ");
    s->math = inputScore();
    printf("英语: ");
    s->english = inputScore();
    printf("C语言: ");
    s->c = inputScore();

    printf("✅ 成绩修改完成！\n");
    pressEnter();
}

// 查看所有学生信息
void listAllStudents()
{
    if (stuHead == NULL)
    {
        printf("❌ 暂无学生数据！\n");
        pressEnter();
        return;
    }

    printLine();
    printf("📋 所有学生信息列表\n");
    printLine();
    printf("姓名\t学号\t班级\t语文\t数学\t英语\tC语言\n");
    printLine();

    Student *p = stuHead;
    while (p)
    {
        printf("%s\t%s\t%s\t%d\t%d\t%d\t%d\n",
               p->name, p->id, p->className,
               p->chinese, p->math, p->english, p->c);
        p = p->next;
    }
    printLine();
    pressEnter();
}

// 保存学生信息到文件
void saveStudents()
{
    FILE *fp = fopen("students.dat", "wb");
    if (!fp)
    {
        printf("❌ 文件打开失败！\n");
        pressEnter();
        return;
    }

    Student *p = stuHead;
    while (p)
    {
        // 只保存数据部分，不保存指针
        fwrite(p, sizeof(Student) - sizeof(Student *), 1, fp);
        p = p->next;
    }

    fclose(fp);
    printf("✅ 学生数据已保存到文件！\n");
    pressEnter();
}

// 从文件加载学生信息
void loadStudents()
{
    FILE *fp = fopen("students.dat", "rb");
    if (!fp)
    {
        printf("ℹ️  暂无历史学生数据，开始使用新数据...\n");
        pressEnter();
        return;
    }

    // 清空原有链表
    Student *temp = stuHead;
    while (temp)
    {
        Student *next = temp->next;
        free(temp);
        temp = next;
    }
    stuHead = NULL;

    // 读取文件数据
    while (1)
    {
        Student *s = (Student *)malloc(sizeof(Student));
        size_t readSize = fread(s, sizeof(Student) - sizeof(Student *), 1, fp);

        if (!readSize)
        {
            free(s);
            break;
        }

        s->next = NULL;
        if (stuHead == NULL)
        {
            stuHead = s;
        }
        else
        {
            Student *p = stuHead;
            while (p->next)
                p = p->next;
            p->next = s;
        }
    }

    fclose(fp);
    printf("✅ 历史学生数据加载完成！\n");
    pressEnter();
}

// ====================== 成绩分析与排名功能 ======================
// 总成绩分析（平均分、总分、最高分、最低分）
void scoreAnalysis()
{
    if (stuHead == NULL)
    {
        printf("❌ 暂无学生数据，无法分析！\n");
        pressEnter();
        return;
    }

    Student *p = stuHead;
    int totalCount = 0;
    int sumChinese = 0, sumMath = 0, sumEnglish = 0, sumC = 0;
    int maxTotal = 0, minTotal = 9999;

    while (p)
    {
        int total = p->chinese + p->math + p->english + p->c;
        sumChinese += p->chinese;
        sumMath += p->math;
        sumEnglish += p->english;
        sumC += p->c;
        totalCount++;

        if (total > maxTotal)
            maxTotal = total;
        if (total < minTotal)
            minTotal = total;

        p = p->next;
    }

    printLine();
    printf("📊 成绩分析报告\n");
    printLine();
    printf("学生总数: %d\n", totalCount);
    printf("语文平均分: %.2f\n", (float)sumChinese / totalCount);
    printf("数学平均分: %.2f\n", (float)sumMath / totalCount);
    printf("英语平均分: %.2f\n", (float)sumEnglish / totalCount);
    printf("C语言平均分: %.2f\n", (float)sumC / totalCount);
    printf("语文总分: %d\n", sumChinese);
    printf("数学总分: %d\n", sumMath);
    printf("英语总分: %d\n", sumEnglish);
    printf("C语言总分: %d\n", sumC);
    printf("最高总分: %d\n", maxTotal);
    printf("最低总分: %d\n", minTotal);
    printLine();
    pressEnter();
}

// 全校总成绩排名
void totalRank()
{
    if (stuHead == NULL)
    {
        printf("❌ 暂无学生数据，无法排名！\n");
        pressEnter();
        return;
    }

    // 复制链表到数组，方便排序
    Student *p = stuHead;
    Student *rankArr[MAX];
    int count = 0;

    while (p && count < MAX)
    {
        rankArr[count++] = p;
        p = p->next;
    }

    // 冒泡排序（按总分降序）
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            int totalJ = rankArr[j]->chinese + rankArr[j]->math + rankArr[j]->english + rankArr[j]->c;
            int totalJ1 = rankArr[j + 1]->chinese + rankArr[j + 1]->math + rankArr[j + 1]->english + rankArr[j + 1]->c;
            if (totalJ < totalJ1)
            {
                Student *temp = rankArr[j];
                rankArr[j] = rankArr[j + 1];
                rankArr[j + 1] = temp;
            }
        }
    }

    // 打印排名
    printLine();
    printf("🏆 全校学生总成绩排名\n");
    printLine();
    printf("排名\t姓名\t班级\t总分\n");
    printLine();
    for (int i = 0; i < count; i++)
    {
        int total = rankArr[i]->chinese + rankArr[i]->math + rankArr[i]->english + rankArr[i]->c;
        printf("%d\t%s\t%s\t%d\n", i + 1, rankArr[i]->name, rankArr[i]->className, total);
    }
    printLine();
    pressEnter();
}

// 班级成绩排名
void classRank()
{
    if (stuHead == NULL)
    {
        printf("❌ 暂无学生数据，无法排名！\n");
        pressEnter();
        return;
    }

    char className[30];
    printf("请输入要查询的班级: ");
    scanf("%s", className);

    // 筛选该班级学生
    Student *p = stuHead;
    Student *classArr[MAX];
    int count = 0;

    while (p && count < MAX)
    {
        if (strcmp(p->className, className) == 0)
        {
            classArr[count++] = p;
        }
        p = p->next;
    }

    if (count == 0)
    {
        printf("❌ 未找到该班级的学生！\n");
        pressEnter();
        return;
    }

    // 冒泡排序（按总分降序）
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            int totalJ = classArr[j]->chinese + classArr[j]->math + classArr[j]->english + classArr[j]->c;
            int totalJ1 = classArr[j + 1]->chinese + classArr[j + 1]->math + classArr[j + 1]->english + classArr[j + 1]->c;
            if (totalJ < totalJ1)
            {
                Student *temp = classArr[j];
                classArr[j] = classArr[j + 1];
                classArr[j + 1] = temp;
            }
        }
    }

    // 打印班级排名
    printLine();
    printf("🏆 %s 班级成绩排名\n", className);
    printLine();
    printf("排名\t姓名\t学号\t语文\t数学\t英语\tC语言\t总分\n");
    printLine();
    for (int i = 0; i < count; i++)
    {
        int total = classArr[i]->chinese + classArr[i]->math + classArr[i]->english + classArr[i]->c;
        printf("%d\t%s\t%s\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, classArr[i]->name, classArr[i]->id,
               classArr[i]->chinese, classArr[i]->math,
               classArr[i]->english, classArr[i]->c, total);
    }
    printLine();
    pressEnter();
}

// 学生个人排名查询
void studentSelfRank()
{
    Student *s = findStudentByUsername(currentUser);
    if (!s)
    {
        printf("❌ 未找到你的个人信息！\n");
        pressEnter();
        return;
    }

    int selfTotal = s->chinese + s->math + s->english + s->c;
    int selfChinese = s->chinese;
    int selfMath = s->math;
    int selfEnglish = s->english;
    int selfC = s->c;

    // 计算各科目排名和总分排名
    int rankTotal = 1, rankChinese = 1, rankMath = 1, rankEnglish = 1, rankC = 1;
    Student *p = stuHead;

    while (p)
    {
        if (p == s)
        {
            p = p->next;
            continue;
        }

        int pTotal = p->chinese + p->math + p->english + p->c;
        if (pTotal > selfTotal)
            rankTotal++;
        if (p->chinese > selfChinese)
            rankChinese++;
        if (p->math > selfMath)
            rankMath++;
        if (p->english > selfEnglish)
            rankEnglish++;
        if (p->c > selfC)
            rankC++;

        p = p->next;
    }

    printLine();
    printf("👤 %s 个人排名信息\n", s->name);
    printLine();
    printf("总分排名: %d (总分: %d)\n", rankTotal, selfTotal);
    printf("语文排名: %d (成绩: %d)\n", rankChinese, selfChinese);
    printf("数学排名: %d (成绩: %d)\n", rankMath, selfMath);
    printf("英语排名: %d (成绩: %d)\n", rankEnglish, selfEnglish);
    printf("C语言排名: %d (成绩: %d)\n", rankC, selfC);
    printLine();
    pressEnter();
}

// ====================== 申诉系统功能 ======================
// 提交成绩申诉
void submitAppeal()
{
    FILE *fp = fopen("appeal.dat", "ab");
    if (!fp)
    {
        printf("❌ 申诉文件创建失败！\n");
        pressEnter();
        return;
    }

    Appeal appeal;
    strcpy(appeal.student, currentUser);

    printf("请输入申诉理由(不超过200字): ");
    scanf("%s", appeal.reason);
    appeal.status = 0; // 0-未处理 1-已处理

    fwrite(&appeal, sizeof(Appeal), 1, fp);
    fclose(fp);

    printf("✅ 申诉提交成功！请等待管理员处理。\n");
    pressEnter();
}

// 查看所有申诉（管理员）
void viewAllAppeals()
{
    FILE *fp = fopen("appeal.dat", "rb");
    if (!fp)
    {
        printf("❌ 暂无申诉记录！\n");
        pressEnter();
        return;
    }

    printLine();
    printf("📢 所有成绩申诉记录\n");
    printLine();

    Appeal appeal;
    int count = 0;
    while (fread(&appeal, sizeof(Appeal), 1, fp))
    {
        count++;
        printf("申诉编号: %d\n", count);
        printf("申诉学生: %s\n", appeal.student);
        printf("申诉理由: %s\n", appeal.reason);
        printf("处理状态: %s\n", appeal.status ? "✅ 已处理" : "❌ 未处理");
        printLine();
    }

    if (count == 0)
        printf("ℹ️  暂无申诉记录！\n");

    fclose(fp);
    pressEnter();
}

// ====================== 用户登录/注册功能 ======================
// 用户注册
void userRegister()
{
    FILE *fp = fopen("users.dat", "ab");
    if (!fp)
    {
        printf("❌ 用户文件创建失败！\n");
        pressEnter();
        return;
    }

    User user;
    printf("----- 账号注册 -----\n");
    printf("请输入用户名: ");
    scanf("%s", user.username);
    printf("请输入密码: ");
    scanf("%s", user.password);
    printf("请选择角色(1-学生 2-教师 3-管理员): ");
    user.role = inputInt(1, 3);
    printf("请输入学号/工号: ");
    scanf("%s", user.id);

    fwrite(&user, sizeof(User), 1, fp);
    fclose(fp);

    printf("✅ 注册成功！\n");
    pressEnter();
}

// 用户登录
int userLogin()
{
    FILE *fp = fopen("users.dat", "rb");
    if (!fp)
    {
        printf("❌ 暂无用户数据，请先注册！\n");
        pressEnter();
        return 0;
    }

    char username[30], password[30];
    printf("----- 账号登录 -----\n");
    printf("请输入用户名: ");
    scanf("%s", username);
    printf("请输入密码: ");
    scanf("%s", password);

    User user;
    while (fread(&user, sizeof(User), 1, fp))
    {
        if (strcmp(user.username, username) == 0 && strcmp(user.password, password) == 0)
        {
            strcpy(currentUser, username);
            fclose(fp);
            printf("✅ 登录成功！欢迎 %s\n", username);
            pressEnter();
            return user.role;
        }
    }

    fclose(fp);
    printf("❌ 用户名或密码错误！\n");
    pressEnter();
    return 0;
}

// ====================== 角色菜单 ======================
// 学生菜单
void studentMenu()
{
    int choice;
    while (1)
    {
        printLine();
        printf("🎓 学生功能菜单\n");
        printLine();
        printf("1. 查看个人信息\n");
        printf("2. 查看个人排名\n");
        printf("3. 提交成绩申诉\n");
        printf("0. 退出登录\n");
        printLine();
        printf("请选择功能: ");
        choice = inputInt(0, 3);

        switch (choice)
        {
        case 1:
            searchStudent(); // 查看自身信息（按当前用户名）
            break;
        case 2:
            studentSelfRank();
            break;
        case 3:
            submitAppeal();
            break;
        case 0:
            printf("👋 退出学生界面，返回主菜单！\n");
            pressEnter();
            return;
        default:
            printf("❌ 输入错误，请重新选择！\n");
            pressEnter();
            break;
        }
    }
}

// 教师菜单
void teacherMenu()
{
    int choice;
    while (1)
    {
        printLine();
        printf("👨‍🏫 教师功能菜单\n");
        printLine();
        printf("1. 添加学生信息\n");
        printf("2. 删除学生信息\n");
        printf("3. 修改学生成绩\n");
        printf("4. 查询学生信息\n");
        printf("5. 成绩分析报告\n");
        printf("6. 全校成绩排名\n");
        printf("7. 班级成绩排名\n");
        printf("8. 保存学生数据\n");
        printf("0. 退出登录\n");
        printLine();
        printf("请选择功能: ");
        choice = inputInt(0, 8);

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            deleteStudent();
            break;
        case 3:
            modifyStudent();
            break;
        case 4:
            searchStudent();
            break;
        case 5:
            scoreAnalysis();
            break;
        case 6:
            totalRank();
            break;
        case 7:
            classRank();
            break;
        case 8:
            saveStudents();
            break;
        case 0:
            printf("👋 退出教师界面，返回主菜单！\n");
            pressEnter();
            return;
        default:
            printf("❌ 输入错误，请重新选择！\n");
            pressEnter();
            break;
        }
    }
}

// 管理员菜单
void adminMenu()
{
    int choice;
    while (1)
    {
        printLine();
        printf("🛠️  管理员功能菜单\n");
        printLine();
        printf("1. 查看所有学生信息\n");
        printf("2. 查看成绩申诉记录\n");
        printf("3. 加载学生数据\n");
        printf("4. 保存学生数据\n");
        printf("0. 退出登录\n");
        printLine();
        printf("请选择功能: ");
        choice = inputInt(0, 4);

        switch (choice)
        {
        case 1:
            listAllStudents();
            break;
        case 2:
            viewAllAppeals();
            break;
        case 3:
            loadStudents();
            break;
        case 4:
            saveStudents();
            break;
        case 0:
            printf("👋 退出管理员界面，返回主菜单！\n");
            pressEnter();
            return;
        default:
            printf("❌ 输入错误，请重新选择！\n");
            pressEnter();
            break;
        }
    }
}

// ====================== 主函数 ======================
int main()
{
    int mainChoice;
    printf("=============================================\n");
    printf("🎉 欢迎使用学生成绩管理系统 🎉\n");
    printf("=============================================\n");

    while (1)
    {
        printLine();
        printf("📌 主菜单\n");
        printLine();
        printf("1. 账号登录\n");
        printf("2. 账号注册\n");
        printf("0. 退出系统\n");
        printLine();
        printf("请选择功能: ");
        mainChoice = inputInt(0, 2);

        switch (mainChoice)
        {
        case 1:
        {
            int role = userLogin();
            if (role == 1)
                studentMenu();   // 学生角色
            else if (role == 2)
                teacherMenu();   // 教师角色
            else if (role == 3)
                adminMenu();    // 管理员角色
            break;
        }
        case 2:
            userRegister();
            break;
        case 0:
            saveStudents(); // 退出前自动保存数据
            printf("👋 感谢使用，系统已退出！\n");
            return 0;
        default:
            printf("❌ 输入错误，请重新选择！\n");
            pressEnter();
            break;
        }
    }
    return 0;
}