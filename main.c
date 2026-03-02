#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char name[20];
    char count[20];
    char class[20];
    int math;
    int c;
    struct node *next;
}stu;

stu* fhead = NULL;

typedef struct {
    char username[20];
    char password[20];
    int role;
}user;

char usc[20];

void add() {
    int n = 0;
    printf("输入增加学生个数:\n");
    scanf("%d", &n);
    stu* head = malloc(sizeof(stu));
    printf("输入学生姓名:\n");
    scanf("%s", head->name);
    printf("输入学生学号:\n");
    scanf("%s", head->count);
    printf("输入学生班级:\n");
    scanf("%s", head->class);
    printf("输入学生数学成绩:\n");
    scanf("%d", &head->math);
    printf("输入学生c语言成绩:\n");
    scanf("%d", &head->c);
    head->next = NULL;
    stu* last = head;
    if (n > 1) {
        n--;
        for (; n > 0; n--) {
            stu* node = malloc(sizeof(stu));
            printf("输入学生姓名:\n");
            scanf("%s", node->name);
            printf("输入学生学号:\n");
            scanf("%s", node->count);
            printf("输入学生班级:\n");
            scanf("%s", node->class);
            printf("输入学生数学成绩:\n");
            scanf("%d", &node->math);
            printf("输入学生c语言成绩:\n");
            scanf("%d", &node->c);
            node->next = NULL;
            last->next = node;
            last = node;
        }
    }
    if (fhead == NULL) {
        fhead = head;
    }
    else {
        stu* p = fhead;
        while (p->next) {
            p = p->next;
        }
        p->next = head;
    }
}

void dele (){
    char dname[20];
    int cmp = 0;
    printf("请输入要删除的学生:\n");
    scanf("%s", dname);
    stu* p = fhead;
    stu* prev = NULL;
    while (p) {
        if (strcmp(p->name, dname) == 0) {
            cmp = 1;
            if (prev == NULL)
                fhead = p->next;
            else
                prev->next = p->next;
            free(p);
            printf("删除成功\n");
            return;
        }
        prev = p;
        p = p->next;
    }
    if (cmp == 0) {
        printf("未找到该学生\n");
    }
}

void modify() {
    int cmp = 0;
    stu* head = fhead;
    printf("请输入要修改的学生姓名:\n");
    char sname[20];
    scanf("%s", sname);
    while (head) {
        if (!strcmp(head->name, sname)) {
            cmp = 1;
            printf("输入学生姓名:\n");
            scanf("%s", head->name);
            printf("输入学生学号:\n");
            scanf("%s", head->count);
            printf("输入学生班级:\n");
            scanf("%s", head->class);
            printf("输入学生数学成绩:\n");
            scanf("%d", &head->math);
            printf("输入学生c语言成绩:\n");
            scanf("%d", &head->c);
            break;
        }
        head = head->next;
    }
    if (cmp == 0) {
        printf("查找错误,请输入正确的学生姓名\n");
    }
}

void search() {
    int cmp = 0;
    printf("请输入要查找的学生姓名:\n");
    char sname[20];
    scanf("%s", sname);
    stu* head = fhead;
    while (head) {
        if (!strcmp(head->name, sname)) {
            cmp = 1;
            printf("学生姓名:%s\n", head->name);
            printf("学生学号:%s\n", head->count);
            printf("学生班级:%s\n", head->class);
            printf("学生数学成绩:%d\n", head->math);
            printf("学生c语言成绩:%d\n", head->c);
            break;
        }
        head = head->next;
    }
    if (cmp == 0) {
        printf("查找错误,请输入正确的学生姓名\n");
    }
}

void stusearch() {
    int cmp = 0;
    stu* head = fhead;
    while (head) {
        if (!strcmp(head->name, usc)) {
            cmp = 1;
            printf("学生姓名:%s\n", head->name);
            printf("学生学号:%s\n", head->count);
            printf("学生班级:%s\n", head->class);
            printf("学生数学成绩:%d\n", head->math);
            printf("学生c语言成绩:%d\n", head->c);
            break;
        }
        head = head->next;
    }
    if (cmp == 0) {
        printf("查找错误\n");
    }
}

void save() {
    FILE *fp = fopen("C:/Users/omen/Desktop/students.dat", "wb");
    stu *p = fhead;
    while (p) {
        fwrite(p, sizeof(stu) - sizeof(stu*), 1, fp);
        p = p->next;
    }
    fclose(fp);
}

void load() {
    FILE *fp = fopen("C:/Users/omen/Desktop/students.dat", "rb");
    if (!fp) {
        printf("文件不存在\n");
        return;
    }
    stu* head = NULL;
    stu* tail = NULL;
    while (1) {
        stu* temp = malloc(sizeof(stu));
        size_t p = fread(temp, sizeof(stu) - sizeof(stu*), 1, fp);
        temp->next = NULL;
        if (!p) {
            free(temp);
            break;
        }
        if (head == NULL) {
            head = temp;
            tail = temp;
        }
        else {
            tail->next = temp;
            tail = temp;
        }
    }
    fclose(fp);
    if (fhead == NULL) {
        fhead = head;
    }
    else {
        tail->next = fhead;
        fhead = head;
    }
}

int login() {
    FILE *fp = fopen("C:/Users/omen/Desktop/user.dat","rb");
    char un[20];
    char pw[20];
    printf("请输入账号:\n");
    scanf("%s", un);
    printf("请输入密码:\n");
    scanf("%s", pw);
    user *old = malloc(sizeof(user));
    while (1) {
        size_t p = fread(old, sizeof(user), 1, fp);
        if (!p) {
            printf("请输入正确的账号密码!\n");
            free(old);
            fclose(fp);
            return 0;
        }
        if (strcmp(un, old->username) == 0 && strcmp(pw, old->password) == 0) {
            int r = old->role;
            strcpy(usc, old->username);
            free(old);
            fclose(fp);
            return r;
        }
    }
}

void regist(){
    FILE *fp = fopen("C:/Users/omen/Desktop/user.dat","ab");
    user* new = malloc(sizeof(user));
    printf("请输入账号:\n");
    scanf("%s", new->username);
    printf("请输入密码:\n");
    scanf("%s", new->password);
    printf("请输入身份:\n"
           "学生请按1\n"
           "教师请按2\n"
           "管理员请按3\n");
    scanf("%d", &new->role);
    fwrite(new, sizeof(user), 1, fp);
    free(new);
    fclose(fp);
}

void totalsort() {
    if (fhead == NULL) {
        printf("请添加学生后重新尝试\n");
        return;
    }
    else {
        stu* p = fhead;
        stu* q = NULL;
        for (; p->next != NULL; p = p->next) {
            for (q = p->next; q != NULL; q = q->next) {
                int sump = p->c + p->math;
                int sumq = q->c + q->math;
                if (sumq > sump) {
                    stu temp = *p;
                    *p = *q;
                    *q = temp;
                    stu* tp = p->next;
                    p->next = q->next;
                    q->next = tp;
                }
            }
        }
        stu* sort = fhead;
        int rank = 1;
        while (sort) {
            printf("%s是第%d名, 总分为%d", sort->name, rank, sort->c + sort->math);
            rank++;
            sort = sort->next;
        }
    }
}

void scoreanlysis() {
    if (fhead == NULL) {
        printf("请添加学生后重新尝试\n");
        return;
    }
    else {
        int cs = 0;
        int ms = 0;
        int n = 0;
        stu* p = fhead;
        while (p) {
            cs += p->c;
            ms += p->math;
            n++;
            p = p->next;
        }
        printf("学生总人数:%d\n", n);
        printf("数学平均分:%.2f\n", (float)ms / n);
        printf("c语言平均分:%.2f\n", (float)cs / n);
        printf("数学总分:%d\n", ms);
        printf("c语言总分:%d\n", cs);
    }
}

void usersearch() {
    printf("请输入要查询的用户名\n");
    char us[20];
    scanf("%s", us);
    FILE* fp = fopen("C:/Users/omen/Desktop/user.dat", "rb");
    if (!fp) {
        printf("文件不存在\n");
        return;
    }
    user temp;
    while (fread(&temp, sizeof(user), 1, fp)) {
        if (strcmp(temp.username, us) == 0) {
            printf("用户名为%s\n", temp.username);
            printf("权限为%d\n", temp.role);
            printf("密码为%s\n", temp.password);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("未查询到结果\n");
}

void deleteuser() {
    int cnt = 1;
    printf("请输入要删除的用户名\n");
    char us[20];
    scanf("%s", us);
    FILE* fp = fopen("C:/Users/omen/Desktop/user.dat", "rb");
    FILE* tp = fopen("C:/Users/omen/Desktop/temp.dat", "wb");
    user temp;
    while (fread(&temp, sizeof(user), 1, fp)) {
        if (strcmp(us, temp.username) == 0) {
            cnt = 0;
            continue;
        }
        fwrite(&temp, sizeof(user), 1, tp);
    }
    fclose(fp);
    fclose(tp);
    if (cnt == 1) {
        printf("未找到要删除的用户\n");
    }
    else {
        remove("C:/Users/omen/Desktop/user.dat");
        rename("C:/Users/omen/Desktop/temp.dat", "C:/Users/omen/Desktop/user.dat");
    }
}

void modifyuser() {
    int cnt = 1;
    printf("请输入要修改的用户名\n");
    char us[20];
    scanf("%s", us);
    FILE* fp = fopen("C:/Users/omen/Desktop/user.dat", "rb");
    FILE* tp = fopen("C:/Users/omen/Desktop/temp.dat", "wb");
    user temp;
    while (fread(&temp, sizeof(user), 1, fp)) {
        if (strcmp(us, temp.username) == 0) {
            cnt = 0;
            printf("请输入要修改的账号名称:\n");
            scanf("%s", temp.username);
            printf("请输入要修改的账号密码:\n");
            scanf("%s", temp.password);
            printf("请输入要修改的权限:\n");
            scanf("%d", &temp.role);
        }
        fwrite(&temp, sizeof(user), 1, tp);
    }
    fclose(fp);
    fclose(tp);
    if (cnt == 1) {
        printf("未找到要修改的用户\n");
    }
    else {
        remove("C:/Users/omen/Desktop/user.dat");
        rename("C:/Users/omen/Desktop/temp.dat", "C:/Users/omen/Desktop/user.dat");
    }
}

void adminmenu() {
    int num;
    while (1) {
        printf("管理员界面\n");
        printf("添加学生账号请按1\n");
        printf("删除学生账号请按2\n");
        printf("修改学生账号请按3\n");
        printf("查询学生账号请按4\n");
        printf("保存数据请按5\n");
        printf("导入数据请按6\n");
        printf("查看成绩排名请按7\n");
        printf("退出请按0\n");
        scanf("%d", &num);
        switch (num) {
            case 1:
                regist();
                break;
            case 2:
                deleteuser();
                break;
            case 3:
                modifyuser();
                break;
            case 4:
                usersearch();
                break;
            case 5:
                save();
                break;
            case 6:
                load();
                break;
            case 7:
                totalsort();
                break;
            case 0:
                return;
            default:
                printf("输入错误！\n");
        }
    }
}

void teachermenu() {
    int num;
    while (1) {
        printf("教师界面\n");
        printf("添加学生请按1\n");
        printf("删除学生请按2\n");
        printf("修改学生请按3\n");
        printf("查询学生请按4\n");
        printf("成绩分析请按5\n");
        printf("下载学生信息请按6\n");
        printf("退出请按0\n");
        scanf("%d", &num);
        switch (num) {
            case 1:
                add();
                break;
            case 2:
                dele();
                break;
            case 3:
                modify();
                break;
            case 4:
                search();
                break;
            case 5:
                scoreanlysis();
                break;
            case 6:
                save();
                break;
            case 0:
                return;
            default:
                printf("输入错误！\n");
        }
    }
}

void studentmenu() {
    int num;
    while (1) {
        printf("学生界面\n");
        printf("查看个人信息请按1\n");
        printf("退出请按0\n");
        scanf("%d", &num);
        switch (num) {
            case 1:
                stusearch();
                break;
            case 0:
                return;
            default:
                printf("输入错误！\n");
        }
    }
}

int main() {
    while (1) {
        int num;
        printf("欢迎使用新生管理系统\n"
               "账号登录请按1\n"
               "账号注册请按2\n"
               "退出请按0\n");
        scanf("%d", &num);
        switch (num) {
            case 1:
                int role = login();
                switch (role) {
                    case 1:
                        studentmenu();
                        break;
                    case 2:
                        teachermenu();
                        break;
                    case 3:
                        adminmenu();
                        break;
                    default:
                        printf("输入错误\n");
                        break;
                }
                break;
            case 2:
                regist();
                break;
            case 0:
                return 0;
            default:
                printf("输入错误\n");
                break;
        }
    }
}