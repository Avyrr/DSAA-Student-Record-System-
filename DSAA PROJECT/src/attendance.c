#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "attendance.h"

#define FILE_ATTENDANCE "data/attendance.txt"
#define MAX_ATTENDANCE 2000

typedef struct { char studentID[20]; char date[20]; char status[12]; char recordedBy[20]; } Attendance;
static void readLine(const char *prompt, char *out, size_t size) {
    int c; printf("%s", prompt); if (!fgets(out, (int)size, stdin)) { out[0]='\0'; return; }
    if (!strchr(out, '\n')) while ((c=getchar())!='\n' && c!=EOF) {}
    out[strcspn(out,"\r\n")]='\0';
}
static int load(Attendance a[]) {
    FILE *f=fopen(FILE_ATTENDANCE,"r"); int n=0; if(!f) return 0;
    while(n<MAX_ATTENDANCE) { int fields=fscanf(f,"%19[^|]|%19[^|]|%11[^|]|%19[^\n]",a[n].studentID,a[n].date,a[n].status,a[n].recordedBy); if(fields==EOF) break; if(fields==4)n++; {int c;while((c=fgetc(f))!='\n'&&c!=EOF){}} }
    fclose(f); return n;
}
static int save(Attendance a[],int n) {
    FILE *f=fopen(FILE_ATTENDANCE,"w"); int i; if(!f){puts("Cannot save attendance file.");return 0;}
    for(i=0;i<n;i++) {
        fprintf(f,"%s|%s|%s|%s\n",a[i].studentID,a[i].date,a[i].status,a[i].recordedBy);
    }
    fclose(f);
    return 1;
}
static int allowedStatus(const char *s) { return !strcmp(s,"PRESENT") || !strcmp(s,"ABSENT") || !strcmp(s,"LATE"); }
static void recordAttendance(const char *userID) {
    Attendance a[MAX_ATTENDANCE]; char id[20],date[20],status[12]; int n=load(a),i,index=-1;
    if(n>=MAX_ATTENDANCE){puts("Attendance storage is full.");return;}
    readLine("Student ID: ",id,sizeof(id)); readLine("Date (YYYY-MM-DD): ",date,sizeof(date));
    puts("Status: [P] Present  [A] Absent  [L] Late"); readLine("Enter status: ",status,sizeof(status));
    if(status[0]=='P'||status[0]=='p')strcpy(status,"PRESENT"); else if(status[0]=='A'||status[0]=='a')strcpy(status,"ABSENT"); 
    
    else if(status[0]=='L'||status[0]=='l')strcpy(status,"LATE");
    if(!id[0]||!date[0]||!allowedStatus(status)||strchr(id,'|')||strchr(date,'|')){puts("Invalid attendance details.");return;}
    for(i=0;i<n;i++) if(!strcmp(a[i].studentID,id)&&!strcmp(a[i].date,date)) index=i;
    if(index<0) index=n++; snprintf(a[index].studentID,sizeof(a[index].studentID),"%s",id); snprintf(a[index].date,sizeof(a[index].date),"%s",date); snprintf(a[index].status,sizeof(a[index].status),"%s",status); snprintf(a[index].recordedBy,sizeof(a[index].recordedBy),"%s",userID);
    if(save(a,n)) puts("Attendance saved. Existing entry for that student/date was updated if present.");
}
static void viewAttendance(const char *userID,int ownOnly) {
    Attendance a[MAX_ATTENDANCE]; int n=load(a),i,found=0,present=0,absent=0,late=0; char id[20];
    if(ownOnly) snprintf(id,sizeof(id),"%s",userID); else readLine("Student ID (leave blank for all): ",id,sizeof(id));
    puts("\nSTUDENT ID         DATE         STATUS       RECORDED BY"); puts("--------------------------------------------------------------");
    for(i=0;i<n;i++) if((ownOnly&&!strcmp(a[i].studentID,id))||(!ownOnly&&(!id[0]||!strcmp(a[i].studentID,id)))) {
        printf("%-18s %-12s %-12s %s\n",a[i].studentID,a[i].date,a[i].status,a[i].recordedBy); found=1;
        if(!strcmp(a[i].status,"PRESENT"))present++; else if(!strcmp(a[i].status,"ABSENT"))absent++; else if(!strcmp(a[i].status,"LATE"))late++;
    }
    if(!found) puts("No attendance records found."); else printf("\nSummary: Present: %d | Absent: %d | Late: %d\n",present,absent,late);
}
void attendanceMenu(const char *userID,const char *role) {
    char input[20]; int choice,canRecord=!strcmp(role,"REGISTRAR")||!strcmp(role,"INSTRUCTOR"),ownOnly=!strcmp(role,"STUDENT");
    do {
        puts("\n===== ATTENDANCE MANAGEMENT =====");
        if(canRecord) puts("[1] Record / Update Attendance");
        puts("[2] View Attendance Records\n[0] Back");
        readLine("Select: ",input,sizeof(input)); choice=atoi(input);
        if(choice==1&&canRecord) recordAttendance(userID);
        else if(choice==2) viewAttendance(userID,ownOnly);
        else if(choice!=0) puts("Invalid option or insufficient permission.");
    } while(choice!=0);
}
