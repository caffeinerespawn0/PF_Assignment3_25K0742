#include <stdio.h>
#include <stdlib.h>
#define FILENAME "members.data"
typedef struct{
	int ID;
	char name[100];
	char batch[50];
	char membership_type[50];
	char date[20];
	char birthdate[20];
	char interest[50];
}student;
student *students = NULL;
int totalstudents = 0;
void loadDatabase() {
    FILE *fp = fopen(FILENAME, "rb"); 
    if (!fp) {
        printf("No previous database found. Starting fresh.\n");
        return;
    }
    student temp;
    while(fread(&temp,sizeof(student),1,fp)==1)
    {
    	students=realloc(students,(totalstudents+1)*sizeof(student));
	
	students[totalstudents]=temp;
	totalstudents++;
}
fclose(fp);
printf("%d records loaded from file\n",totalstudents);
}
void saveDatabase()
{ int i;
FILE *fp = fopen(FILENAME, "wb"); 
    if (!fp) {
        printf("cannot open file.\n");
        return;
    }
    for(i=0;i<totalstudents;i++)
    {
    	fwrite(&students[i], sizeof(student), 1, fp);
	}
	fclose(fp);
	printf("total %d records saved",totalstudents);	
}
void addStudents()
{
	int i;
	student new_student;
	printf("enter newstudent id: ");
	scanf("%d",&new_student.ID);
	for(i=0;i<totalstudents;i++)
	{
		if(students[i].ID==new_student.ID)
		{
			printf("student record already exists");
			return;
		}
	}
	 printf("Enter full name: ");
    scanf(" %[^\n]", new_student.name);

    printf("Enter batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", new_student.batch);

    printf("Enter membership type (IEEE/ACM): ");
    scanf("%s", new_student.membership_type);

    printf("Enter registration date (YYYY-MM-DD): ");
    scanf("%s", new_student.date);

    printf("Enter birthdate (YYYY-MM-DD): ");
    scanf("%s", new_student.birthdate);

    printf("Enter interest (IEEE/ACM/Both): ");
    scanf("%s", new_student.interest);
    students=realloc(students,(totalstudents+1)*sizeof(student));
    if(!students)
    {
    	printf("memory allocation failed\n");
    	return;
	}
	students[totalstudents]=new_student;
	totalstudents++;

	FILE *fp = fopen(FILENAME, "ab"); 
    if (!fp) {
        printf("error opening file.\n");
        return;
    }
    fwrite(&new_student,sizeof(student),1,fp);
    fclose(fp);
    printf("students added successfully");
}
//update batch or membership
void update()
{
    int i;
    if (totalstudents == 0)
    {
        printf("no student found");
        return;
    }

    int id;
    printf("enter id: ");
    scanf("%d", &id);

    for (i = 0; i < totalstudents; i++)
    {
        if (students[i].ID == id)
        {
            int choice;
            printf("1. batch\n2. membership type\n");
            printf("enter choice: ");
            scanf("%d", &choice);
            while (getchar() != '\n');

            if (choice == 1)
            {
                printf("Enter new batch (CS/SE/Cyber Security/AI): ");
                scanf("%s", students[i].batch);
            }
            else if (choice == 2)
            {
                printf("Enter new membership type (IEEE/ACM): ");
                scanf("%s", students[i].membership_type);
            }
            else
            {
                printf("Invalid choice!\n");
                return;
            }

            FILE *fp = fopen(FILENAME, "wb");
            if (!fp)
            {
                printf("error opening file.\n");
                return;
            }

            fwrite(students, sizeof(student), totalstudents, fp);
            fclose(fp);

            printf("record updated successfully");
            return; 
        }
    }
    printf("id not found");
}
void deleteStudents() {
    if (totalstudents == 0) {
        printf("No student found.\n");
        return;
    }
    int id, i, index = -1;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    for (i = 0; i < totalstudents; i++) {
        if (students[i].ID == id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Student not found.\n");
        return;
    }
    for (i = index; i < totalstudents - 1; i++) {
        students[i] = students[i + 1];
    }

    totalstudents--;
    if (totalstudents > 0) {
        student *temp = realloc(students, totalstudents * sizeof(student));
        if (temp != NULL) {
            students = temp;
        }
    } 
    else {
        free(students);
        students = NULL;
}
    FILE *fp = fopen(FILENAME, "wb");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    fwrite(students, sizeof(student), totalstudents, fp);
    fclose(fp);

    printf("Student deleted successfully.\n");
}

int main() {
	int choice;
	//the program will first show the existing record
	loadDatabase();

    while (1) {
        printf("\n IEEE/ACM Membership Manager \n");
        printf("1. Add Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudents();
                break;
            case 2:
                update();
                break;
            case 3:
                deleteStudents();
                break;
            case 4:
                if (totalstudents == 0) {
                    printf("No students to display.\n");
                } else {
                    printf("\n--- All Students ---\n");
                    for (int i = 0; i < totalstudents; i++) {
                        printf("ID: %d\nname: %s\nbatch: %s\nmembership: %s\nregistration date: %s\nbirthdate: %s\ninterest: %s\n\n",
                            students[i].ID,students[i].name,students[i].batch,students[i].membership_type, students[i].date, students[i].birthdate,
                            students[i].interest);
        }
}
             break;
            case 5:
                saveDatabase();
                break;
            case 6:
                saveDatabase();
                printf("Exiting program...\n");
                if (students != NULL) free(students);
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
      }
  }

    return 0;
}
	
	

