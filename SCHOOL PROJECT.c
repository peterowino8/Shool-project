#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENT 200
#define MAX_COURSE 50

char USERNAME[] = "admin";
char PASSWORD[] = "1234";

typedef struct{
    char coursename[100];
    char coursecode[10];
}Course;

typedef struct{

    char student_name[30];
    char course[30];
    char code[10];
    char regno[20];

    int student_ID;
    int year;

    char phone[20];
    char email[40];

}Student;

Student students[MAX_STUDENT];
Course courses[MAX_COURSE];

int count = 0;
int coursenum = 0;

void saveStudents(){

    FILE *fp = fopen("students.dat","wb");

    if(fp==NULL){
        printf("FILE ERROR\n");
        return;
    }

    fwrite(&count,sizeof(int),1,fp);
    fwrite(students,sizeof(Student),count,fp);

    fclose(fp);
}

void loadStudents(){

    FILE *fp = fopen("students.dat","rb");

    if(fp==NULL){
        return;
    }

    fread(&count,sizeof(int),1,fp);
    fread(students,sizeof(Student),count,fp);

    fclose(fp);
}

int login(){

    char user[30];
    char pass[30];

    int attempts = 3;

    while(attempts>0){

        printf("\n===== ADMIN LOGIN =====\n");

        printf("USERNAME: ");
        fgets(user,30,stdin);
        user[strcspn(user,"\n")] = 0;

        printf("PASSWORD: ");
        fgets(pass,30,stdin);
        pass[strcspn(pass,"\n")] = 0;

        if(strcmp(user,USERNAME)==0 && strcmp(pass,PASSWORD)==0){

            printf("LOGIN SUCCESSFUL\n");
            return 1;
        }

        attempts--;

        printf("INVALID LOGIN\n");
        printf("ATTEMPTS LEFT: %d\n",attempts);
    }

    return 0;
}

void addcourse(){

    int n;

    printf("HOW MANY COURSES DO YOU WANT TO ADD? ");
    scanf("%d",&n);
    getchar();

    if(n<=0){
        printf("INVALID NUMBER\n");
        return;
    }

    if(coursenum + n > MAX_COURSE){

        printf("NOT ENOUGH SPACE\n");
        printf("ONLY %d SPACES LEFT\n", MAX_COURSE - coursenum);
        return;
    }

    for(int i=0;i<n;i++){

        printf("\nENTER DETAILS FOR COURSE %d\n", i+1);

        printf("COURSE NAME: ");
        fgets(courses[coursenum].coursename,100,stdin);
        courses[coursenum].coursename[strcspn(courses[coursenum].coursename,"\n")] = 0;

        printf("COURSE CODE: ");
        fgets(courses[coursenum].coursecode,10,stdin);
        courses[coursenum].coursecode[strcspn(courses[coursenum].coursecode,"\n")] = 0;

        coursenum++;
    }

    printf("\n%d COURSE(S) ADDED SUCCESSFULLY\n", n);
}

void displaycourse(){

    if(coursenum==0){

        printf("NO COURSES AVAILABLE\n");
        return;
    }

    printf("\n===== COURSE LIST =====\n");

    for(int i=0;i<coursenum;i++){

        printf("%d. %s (%s)\n",i+1,courses[i].coursename,courses[i].coursecode);
    }
}

void generateReg(int i){

    sprintf(students[i].regno,"%s/%03d/%d",
            students[i].code,
            i+1,
            students[i].year);
}

void addStudent(){

    if(count>=MAX_STUDENT){

        printf("STUDENT LIMIT REACHED\n");
        return;
    }

    printf("\n===== STUDENT ADMISSION =====\n");

    printf("STUDENT NAME: ");
    fgets(students[count].student_name,30,stdin);
    students[count].student_name[strcspn(students[count].student_name,"\n")] = 0;

    printf("STUDENT ID: ");
    scanf("%d",&students[count].student_ID);
    getchar();

    displaycourse();

    int choice;

    printf("SELECT COURSE NUMBER: ");
    scanf("%d",&choice);
    getchar();

    if(choice<1 || choice>coursenum){

        printf("INVALID COURSE\n");
        return;
    }

    strcpy(students[count].course,courses[choice-1].coursename);
    strcpy(students[count].code,courses[choice-1].coursecode);

    printf("YEAR OF ADMISSION: ");
    scanf("%d",&students[count].year);
    getchar();

    printf("PHONE NUMBER: ");
    fgets(students[count].phone,20,stdin);
    students[count].phone[strcspn(students[count].phone,"\n")] = 0;

    printf("EMAIL: ");
    fgets(students[count].email,40,stdin);
    students[count].email[strcspn(students[count].email,"\n")] = 0;

    generateReg(count);

    count++;

    saveStudents();

    printf("STUDENT ADDED SUCCESSFULLY\n");
}

void studentList(){

    if(count==0){

        printf("NO STUDENTS REGISTERED\n");
        return;
    }

    printf("\n===== STUDENT LIST =====\n");

    for(int i=0;i<count;i++){

        printf("\nNAME: %s\n",students[i].student_name);
        printf("ID: %d\n",students[i].student_ID);
        printf("COURSE: %s\n",students[i].course);
        printf("REG NO: %s\n",students[i].regno);
    }
}

void searchStudent(){

    int id;

    printf("ENTER STUDENT ID: ");
    scanf("%d",&id);
    getchar();

    for(int i=0;i<count;i++){

        if(students[i].student_ID == id){

            printf("\nSTUDENT FOUND\n");

            printf("NAME: %s\n",students[i].student_name);
            printf("COURSE: %s\n",students[i].course);
            printf("REG NO: %s\n",students[i].regno);
            printf("PHONE: %s\n",students[i].phone);
            printf("EMAIL: %s\n",students[i].email);

            return;
        }
    }

    printf("STUDENT NOT FOUND\n");
}

void deleteStudent(){

    int id;

    printf("ENTER STUDENT ID TO DELETE: ");
    scanf("%d",&id);
    getchar();

    for(int i=0;i<count;i++){

        if(students[i].student_ID == id){

            for(int j=i;j<count-1;j++){

                students[j] = students[j+1];
            }

            count--;

            saveStudents();

            printf("STUDENT DELETED\n");
            return;
        }
    }

    printf("STUDENT NOT FOUND\n");
}

int main(){

    loadStudents();

    if(!login()){

        printf("ACCESS DENIED\n");
        return 0;
    }

    int choice;

    while(1){

        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");

        printf("1. ADD STUDENT\n");
        printf("2. STUDENT LIST\n");
        printf("3. SEARCH STUDENT\n");
        printf("4. DELETE STUDENT\n");
        printf("5. ADD COURSE\n");
        printf("6. DISPLAY COURSES\n");
        printf("7. EXIT\n");

        printf("ENTER CHOICE: ");
        scanf("%d",&choice);
        getchar();

        switch(choice){

        case 1:
            addStudent();
            break;

        case 2:
            studentList();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            addcourse();
            break;

        case 6:
            displaycourse();
            break;

        case 7:
            printf("SYSTEM CLOSED\n");
            return 0;

        default:
            printf("INVALID OPTION\n");
        }
    }

    return 0;
}
