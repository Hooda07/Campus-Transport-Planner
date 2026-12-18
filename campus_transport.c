/* Campus Transport Planning System
   Calculates route distance, buses needed, seat use, trip cost
   and stop-wise allocation. Sample data only - replace with survey data. */
#include <stdio.h>
#include <string.h>
#define MAX_STOPS 100
typedef struct { char route; int seq; char name[40]; double km; int students; } Stop;
typedef struct { int seats; double diesel; double mileage; double maint; double crew; } Config;
Stop stops[MAX_STOPS]; int nstops=0;
Config cfg={50,90.0,4.0,8.0,1400.0};
void add_stop(char r,int seq,const char *name,double km,int students){
 if(nstops>=MAX_STOPS){printf("Database full.\n");return;}
 Stop *s=&stops[nstops++];s->route=r;s->seq=seq;s->km=km;s->students=students;
 strncpy(s->name,name,sizeof(s->name)-1);s->name[sizeof(s->name)-1]='\0';
}
void sort_stops(void){
 for(int i=0;i<nstops-1;i++)for(int j=0;j<nstops-1-i;j++){
  Stop *a=&stops[j],*b=&stops[j+1];
  if(a->route>b->route||(a->route==b->route&&a->seq>b->seq)){Stop t=*a;*a=*b;*b=t;}
 }
}
void load_sample_data(void){
 add_stop('A',1,"Samalkha Bus Stand",15,38);add_stop('A',2,"Panipat Toll Plaza",3,22);
 add_stop('A',3,"Sanjay Chowk",4,31);add_stop('B',1,"Israna",10,18);
 add_stop('B',2,"Panipat Bus Stand",2,44);add_stop('B',3,"Model Town",5,27);
}
double plan_route(int first,int last,int *tot_students,int *tot_buses){
 double dist=0;int students=0;
 for(int i=first;i<=last;i++){dist+=stops[i].km;students+=stops[i].students;}
 int buses=(students+cfg.seats-1)/cfg.seats;
 double seat_use=buses?100.0*students/(buses*cfg.seats):0;
 double trip=2*dist*(cfg.diesel/cfg.mileage+cfg.maint)+cfg.crew/2;
 double daily=buses*2*trip;
 printf("\n=== Route %c ===\n",stops[first].route);
 printf("Distance (one way): %.1f km\n",dist);
 printf("Students: %d   Buses needed: %d   Seat use: %.0f%%\n",students,buses,seat_use);
 printf("Round trip cost per bus: Rs %.0f\n",trip);printf("Daily route cost: Rs %.0f\n",daily);
 printf("\n%-22s %-9s %-14s %s\n","Stop","Students","Km to campus","Allocation");
 int bus=1,free_seats=cfg.seats;double left=dist;
 for(int i=first;i<=last;i++){
  int w=stops[i].students;char alloc[100]="";
  while(w>0){if(free_seats==0){bus++;free_seats=cfg.seats;}int t=w<free_seats?w:free_seats;
   char part[30];sprintf(part,"%sBus %d: %d",alloc[0]?", ":"",bus,t);strcat(alloc,part);w-=t;free_seats-=t;}
  printf("%-22s %-9d %-14.1f %s\n",stops[i].name,stops[i].students,left,alloc);left-=stops[i].km;
 }
 *tot_students+=students;*tot_buses+=buses;return daily;
}
void plan_all(void){
 if(nstops==0){printf("No stops yet. Add a stop first.\n");return;}sort_stops();
 int students=0,buses=0;double cost=0;int first=0;
 for(int i=1;i<=nstops;i++)if(i==nstops||stops[i].route!=stops[first].route){cost+=plan_route(first,i-1,&students,&buses);first=i;}
 printf("\n=== Campus total ===\nStudents: %d   Buses: %d\n",students,buses);
 printf("Daily cost: Rs %.0f   Cost per student per day: Rs %.0f\n",cost,students?cost/students:0.0);
}
void add_stop_menu(void){
 char route,name[40];int seq,students;double km;
 printf("Route letter: ");scanf(" %c",&route);printf("Stop order number: ");scanf("%d",&seq);
 printf("Stop name (no spaces, use _): ");scanf("%39s",name);printf("Km to next stop: ");scanf("%lf",&km);
 printf("Number of students: ");scanf("%d",&students);
 if(km<0||students<0){printf("Values cannot be negative.\n");return;}
 add_stop(route>='a'&&route<='z'?route-32:route,seq,name,km,students);printf("Stop added.\n");
}
void set_config_menu(void){
 printf("Seats per bus: ");scanf("%d",&cfg.seats);printf("Diesel Rs per litre: ");scanf("%lf",&cfg.diesel);
 printf("Mileage km per litre: ");scanf("%lf",&cfg.mileage);printf("Maintenance Rs per km: ");scanf("%lf",&cfg.maint);
 printf("Crew Rs per bus per day: ");scanf("%lf",&cfg.crew);
 if(cfg.seats<1)cfg.seats=1;if(cfg.mileage<=0)cfg.mileage=1;
}
int main(void){
 int choice;load_sample_data();
 do{printf("\nCAMPUS TRANSPORT PLANNER\n1. Show plan (distance, buses, cost, allocation)\n2. Add a stop\n3. Change fleet and cost settings\n0. Exit\nChoice: ");
  if(scanf("%d",&choice)!=1)break;if(choice==1)plan_all();else if(choice==2)add_stop_menu();else if(choice==3)set_config_menu();
 }while(choice!=0);return 0;
}
