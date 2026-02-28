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

typedef struct {
    char username[20];
    char password[20];
    int role;
}user;

stu* add() {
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
    return head;
}

void dele (stu* *head){
    stu* fhead = *head;
    stu* last = NULL;
    int cmp = 0;
    printf("请输入要删除的学生姓名:\n");
    char dname[20];
    scanf("%s", dname);
    while (fhead) {
        if (!strcmp(fhead->name, dname)) {
            cmp = 1;
            if (last) {
                last->next = fhead->next;
            }
            else {
                *head = fhead->next;
            }
            free(fhead);
            break;
        }
        last = fhead;
        fhead = fhead->next;
    }
    if (cmp == 0) {
        printf("删除错误,请输入正确的学生姓名\n");
    }
}

void modify(stu* head) {
    int cmp = 0;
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

void search(stu* head) {
    int cmp = 0;
    printf("请输入要查找的学生姓名:\n");
    char sname[20];
    scanf("%s", sname);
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

void save(stu* head) {
    FILE *fp = fopen("C:/Users/omen/Desktop/students.dat", "wb");
    stu *p = head;
    while (p) {
        fwrite(p, sizeof(stu) - sizeof(stu*), 1, fp);
        p = p->next;
    }
    fclose(fp);
}

stu* load() {
    FILE *fp = fopen("C:/Users/omen/Desktop/students.dat", "rb");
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
    return head;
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
int main() {
    
}