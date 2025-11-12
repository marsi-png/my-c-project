#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
typedef struct {
int id;
char emri[20];
char mbiemri[20];
char ditelindja[20]; // ne formatin dd/mm/yy
} Student;
typedef struct {
int id;
char emri[20];
char mbiemri[20];
char ditelindja[20];
char kategorite[3][20];
} Instruktor;
typedef struct {
int id;
char kategoria[20];
char dataNisjes[20];
char ditet[50];
char orari[20];
int student_id[6];
int instruktor_id;
int count_student;
} Kurs;
Student studente[100];
Instruktor instruktore[50];
Kurs kurse[50];
int count_student = 0;
int count_instruktor = 0;
int count_kurs = 0;
int llogaritMoshen(char ditelindja[20]) {
int dita, muaji, viti;
scanf(ditelindja, "%d/%d/%d", &dita, &muaji, &viti);
time_t t = time(NULL);

struct tm *currentTime = localtime(&t);
int current_year = currentTime->tm_year + 1900;
int mosha = current_year - viti;
if (currentTime->tm_mon + 1 < muaji|| (currentTime->tm_mon + 1
== muaji && currentTime->tm_mday < dita)) {
mosha--;
}
return mosha;
}
void krijoStudent() {
char ditelindja[20];
printf("Jep daten e lindjes ne formatin dd/mm/yy: ");
scanf("%s", &ditelindja);
int mosha = llogaritMoshen(ditelindja);
if(mosha < 5 || mosha > 14) {
printf("Ky student nuk mund te regjistrohet pasi nuk ka moshen e lejuar per kurset!\n");
printf("Studenti esht %d vjec.", mosha);
} else {
Student s;
strcpy(s.ditelindja, ditelindja);
printf("Shkruani ID e studentit: ");
scanf("%d", &s.id);
printf("Shkruani emrin: ");
scanf("%s", &s.emri);
printf("Shkruani mbiemrin: ");
scanf("%s", &s.mbiemri);
studente[count_student] = s;
count_student++;
FILE *file = fopen("student.dat", "ab");
if (file != NULL) {
fwrite(&s, sizeof(Student), 1, file);
fclose(file);
printf("Studenti u krijua me sukses.\n");
} else {

printf("Error në hapjen e skedarit student.dat.\n");
}
}
}
void krijoInstruktor() {
Instruktor instruktor;
char kategori[60];
printf("Shkruani ID e instruktorit: ");
scanf("%d", &instruktor.id);
printf("Shkruani emrin e instruktorit: ");
scanf("%s", &instruktor.emri);
printf("Shkruani mbiemrin e instruktorit: ");
scanf("%s", &instruktor.mbiemri);
printf("Shkruani ditelindjen e instruktorit ne formatin dd/mm/yy: ");
scanf("%s", &instruktor.ditelindja);
printf("Shkruani kategorite e lendeve ku instrukton ne formatin X/Y/Z: ");
scanf("%s", &kategori);
int i = 0;
char *lenda = strtok(kategori, "/");
while (lenda != NULL && i < 3) {
strcpy(instruktor.kategorite[i], lenda);
lenda = strtok(NULL, "/");
i++;
}
bool valid = true;
for(int indeks = 0; indeks < i; indeks++) {
if (strcmp(instruktor.kategorite[indeks], "Robotike") == 0 &&
strcmp(instruktor.kategorite[indeks], "Programim") == 0 &&
strcmp(instruktor.kategorite[indeks], "Graphic Design") == 0) {
printf("Kategoria e kursit %s nuk perfshihet ne programin e kurseve.\n", instruktor.kategorite[indeks]);
valid = false;
break;
}
}

if(valid) {
instruktore[count_instruktor] = instruktor;
count_instruktor++;
FILE *file = fopen("instruktor.dat", "ab");
if (file != NULL) {
fwrite(&instruktor, sizeof(Instruktor), 1, file);
fclose(file);
printf("Instruktori u krijua me sukses.\n");
} else {
printf("Error në hapjen e skedarit instruktor.dat.\n");
}
}
}
void krijoKurs() {
Kurs k;
printf("Shkruani ID e kursit: ");
scanf("%d", &k.id);
char kategori[20];
printf("Shkruani kategorine e kursit: ");
scanf("%s", &kategori);
if(strcmp(kategori, "Robotike") == 1 || strcmp(kategori,
"Programim") == 1 || strcmp(kategori, "Graphic Design") == 1) {
strcpy(k.kategoria, kategori);
int id;
bool found = false;
while(!found) {
printf("Jepni ID e instruktorit per kete kurs: ");
scanf("%d", &id);
for(int i = 0; i < count_instruktor; i++) {
if(instruktore[i].id == id) {
for(int indeks = 0; indeks < 3; indeks++) {
if(strcmp(instruktore[i].kategorite[indeks], kategori) ==
1) {
found = true;

k.instruktor_id = id;
break;
}
}
}
}
if(!found) {
printf("Ky instruktor nuk mund te zhvilloje kete kurs, ju lutem zgjidhni nje instruktor tjeter!\n");
}
}
printf("Shkruani daten e nisjes se kursit ne formatin dd/mm/yy:");
scanf("%s", &k.dataNisjes);
printf("Shkruani ditet ne te cilat do te zhvillohet kursi: ");
scanf("%s", &k.ditet);
printf("Shkruani orarin e fillimit te kursit ne formatin'hh:mm': ");
scanf("%s", &k.orari);
kurse[count_kurs] = k;
count_kurs++;
FILE *file = fopen("kurs.dat", "ab");
if (file != NULL) {
fwrite(&k, sizeof(Kurs), 1, file);
fclose(file);
printf("Kursi u krijua me sukses.\n");
} else {
printf("Error në hapjen e skedarit kurs.dat.\n");
}
} else {
printf("Kategoria %s nuk perfshihet ne programin e kurseve.\n",
kategori);
}
}
bool studentFound(int id) {
bool found = false;
for(int i = 0; i < 100; i++) {
if(studente[i].id==id) {

found = true;
break;
}
}
return found;
}
void regjistroStudent(int idStudenti, int idKursi) {
bool kursFound = false;
if(studentFound(idStudenti)) {
for(int i = 0; i < count_kurs; i++) {
if(kurse[i].id==idKursi) {
kursFound = true;
if(kurse[i].count_student<6) {
kurse[i].student_id[kurse[i].count_student] = idStudenti;
kurse[i].count_student++;
FILE *file = fopen("student_kurs.dat", "ab");
if (file != NULL) {
fwrite(&idStudenti, sizeof(int), 1, file);
fwrite(&idKursi, sizeof(int), 1, file);
fclose(file);
printf("Studenti me id %d u regjistrua me sukses ne kursin me id %d!\n", idStudenti, idKursi);
} else {
printf("Error në hapjen e skedarit student_kurs.dat.\n");
}
} else {
printf("Ky grup eshte i plotesuar me studente, zgjidhni nje kurs tjeter!\n");
return;
}
}
}
if (!kursFound) {
printf("Kursi me id %d nuk u gjet.\n", idKursi);
}
} else {
printf("Studenti me id %d nuk eshte i regjistruar ne sistem.\n", idStudenti);
}
}
void fshijInstruktor(int id) {

bool found = false;
bool instrukton = false;
for(int i = 0; i < 50; i++) {
if(instruktore[i].id==id) {
found = true;
for(int j = 0; j < 3; j++) {
if(instruktore[i].kategorite[j]!=NULL) {
instrukton = true;
for(int indeks = i; indeks < 49; indeks++) {
instruktore[i] = instruktore[i+1];
}
count_instruktor--;
printf("Instruktori me id %d u fshi me sukses!\n", id);
return;
}
}
if(instrukton==false) {
printf("Insruktori me id %d u gjet ne sistem por ai nuk mund te fshihet pasi nuk instrukton asnje kurs.\n", id);
return;
}
}
}
if(found==false) {
printf("Instruktori me id %d nuk u gjet ne sistem.\n", id);
}
}
bool kursKaStudente(int id) {
for (int i = 0; i < count_kurs; i++) {
if (kurse[i].id == id) {
return kurse[i].count_student > 0;
}
}
return false;
}
void fshijKurs(int id) {
bool found = false;
bool kaStudente = kursKaStudente(id);
for(int i = 0; i < count_kurs; i++) {
if(kurse[i].id==id) {
found = true;

if(!kaStudente) {
for(int indeks = i; indeks < count_kurs - 1; indeks++) {
kurse[indeks] = kurse[indeks+1];
}
count_kurs--;
printf("Kursi me id %d u fshi me sukses!\n", id);
return;
} else {
printf("Kursi me id %d nuk mund të fshihet pasi ka studentë të regjistruar.\n", id);
return;
}
}
}
if (!found) {
printf("Kursi me id %d nuk u gjet ne sistem.\n", id);
}
}
void cregjistroStudent(int idStudent, int idKursi) {
bool studentExists = false;
bool studentIRegjistruar = false;
for(int i = 0; i < 100; i++) {
if(studente[i].id==idStudent) {
studentExists = true;
break;
}
}
if(studentExists) {
for(int j = 0; j < count_kurs; j++) {
if(kurse[j].id==idKursi) {
for(int indeksi = 0; indeksi < kurse[j].count_student;
indeksi++) {
if(kurse[j].student_id[indeksi]==idStudent) {
studentIRegjistruar = true;
for(int k = indeksi; k < kurse[j].count_student - 1; k++) {
kurse[j].student_id[indeksi] = kurse[j].student_id[indeksi + 1];
}
kurse[j].student_id[kurse[j].count_student - 1] = 0;
kurse[j].count_student--;
printf("Studenti me id %d u cregjistrua me sukses nga kursi me id %d.\n", idStudent, idKursi);
return;
}

}
break;
}
}
} else {
printf("Studenti me id %d nuk eshte i regjistruar ne sistem.\n", idStudent);
}
}
void listoKurse() {
if (count_kurs == 0) {
printf("Nuk ka kurse te regjistruara ne sistem.\n");
return;
}
printf("Lista e kurseve:\n");
for (int i = 0; i < count_kurs; i++) {
printf("ID e kursit: %d\n", kurse[i].id);
printf("Kategoria: %s\n", kurse[i].kategoria);
printf("Data e nisjes: %s\n", kurse[i].dataNisjes);
printf("Ditet: %s\n", kurse[i].ditet);
printf("Orari: %s\n", kurse[i].orari);
printf("Numri i studenteve: %d\n",
kurse[i].count_student);
printf("\n");
}
}
void listoStudente() {
if (count_student == 0) {
printf("Nuk ka studente te regjistruar ne sistem.\n");
return;
}
printf("Lista e studenteve:\n");
for (int i = 0; i < count_student; i++) {
printf("ID e studentit: %d\n", studente[i].id);
printf("Emri: %s\n", studente[i].emri);
printf("Mbiemri: %s\n", studente[i].mbiemri);
printf("Ditelindja: %s\n", studente[i].ditelindja);
printf("\n");
}
}

void listoInstruktore() {
if (count_instruktor == 0) {
printf("Nuk ka instruktore ne sistem.\n");
return;
}
printf("Lista e instruktoreve:\n");
for (int i = 0; i < count_instruktor; i++) {
printf("ID e instruktorit: %d\n", instruktore[i].id);
printf("Emri: %s\n", instruktore[i].emri);
printf("Mbiemri: %s\n", instruktore[i].mbiemri);
printf("Ditelindja: %s\n", instruktore[i].ditelindja);
printf("Kategorite e lendeve: ");
for (int j = 0; j < 3; j++) {
if(instruktore[i].kategorite[j][0] != '\0') {
printf("%s ", instruktore[i].kategorite[j]);
}
}
printf("\n\n");
}
}
void listoStudentetNeKurs(int idKurs) { //merr si parameter id e kursit
bool kursFound = false;
for (int i = 0; i < count_kurs; i++) {
if (kurse[i].id == idKurs) {
kursFound = true;
printf("Studentet ne kursin me ID %d:\n", idKurs);
printf("Kategoria: %s\n", kurse[i].kategoria);
printf("Data e nisjes: %s\n", kurse[i].dataNisjes);
printf("Ditet: %s\n", kurse[i].ditet);
printf("Orari: %s\n", kurse[i].orari);
printf("\n");
if (kurse[i].count_student == 0) {
printf("Nuk ka studente te regjistruar ne kete kurs.\n");
} else {
printf("Studentet:\n");
for (int j = 0; j < kurse[i].count_student; j++) {
for (int k = 0; k < count_student; k++) {

if (studente[k].id ==
kurse[i].student_id[j]) {
printf("%s %s\n", studente[k].emri, studente[k].mbiemri);
break;
}
}
}
}
break;
}
}
if (!kursFound) {
printf("Kursi me ID %d nuk u gjet ne sistem.\n",
idKurs);
}
}
void listoKurset(int idInstruktor) { //merr si parameter id e instruktorit
bool instruktorFound = false;
for (int i = 0; i < count_kurs; i++) {
if (kurse[i].instruktor_id == idInstruktor) {
instruktorFound = true;
printf("Kursi me ID %d:\n", kurse[i].id);
printf("Kategoria: %s\n", kurse[i].kategoria);
printf("Data e nisjes: %s\n", kurse[i].dataNisjes);
printf("Ditet: %s\n", kurse[i].ditet);
printf("Orari: %s\n", kurse[i].orari);
printf("\n");
}
}
if (!instruktorFound) {
printf("Instruktori me ID %d nuk instrukton ndonje kurs.\n",
idInstruktor);
}
}
void listoFemijetEInstruktorit(int idInstruktor) {
bool instruktorFound = false;

for (int i = 0; i < count_kurs; i++) {
if (kurse[i].instruktor_id == idInstruktor) {
instruktorFound = true;
listoStudentetNeKurs(kurse[i].id);
printf("\n");
}
}
if (!instruktorFound) {
printf("Instruktori me ID %d nuk instrukton asnje student.\n",
idInstruktor);
}
}
void menu() {
int input;
printf("\nMENU\n");
printf("1. Regjistrimi i nje studenti ne sistem\n");
printf("2. Regjistrimi i nje instruktori ne sistem\n");
printf("3. Krijimi i një kursi\n");
printf("4. Regjistrimi i nje studenti ne nje kurs\n");
printf("5. Fshirja e nje instruktori\n");
printf("6. Fshirja e nje kursi\n");
printf("7. Cregjistrimi i nje studenti\n");
printf("8. Listimi i kurseve\n");
printf("9. Listimi i studenteve\n");
printf("10. Listimi i instruktoreve\n");
printf("11. Listimi i studenteve ne nje kurs\n");
printf("12. Listimi i kurseve qe jep nje instruktor\n");
printf("13. Listimi i studenteve te nje instruktori\n");
printf("0. Dalje\n");
scanf("%d", &input);
do {
switch (input) {
case 1:
krijoStudent();
break;
case 2:
krijoInstruktor();
break;
case 3:
krijoKurs();

break;
case 4: {
int idStudent, idKursi;
printf("Jepni ID e studentit qe doni te regjistroni: ");
scanf("%d", &idStudent);
printf("Jepni ID e kursit ku doni te regjistroni studentin: ");
scanf("%d", &idKursi);
regjistroStudent(idStudent, idKursi);
break;
}
case 5: {
int idInstruktor;
printf("Jepni ID e instruktorit qe doni te fshini: ");
scanf("%d", &idInstruktor);
fshijInstruktor(idInstruktor);
break;
}
case 6: {
int idKursi;
printf("Jepni ID e kursit qe doni te fshini: ");
scanf("%d", &idKursi);
fshijKurs(idKursi);
break;
}
case 7: {
int idStudent, idKursi;
printf("Jepni ID e studentit qe doni te cregjistroni: ");
scanf("%d", &idStudent);
printf("Jepni ID e kursit nga i cili doni te cregjistroni studentin: ");
scanf("%d", &idKursi);
cregjistroStudent(idStudent, idKursi);
break;
}
case 8:
listoKurse();
break;
case 9:
listoStudente();

break;
case 10:
listoInstruktore();
break;
case 11: {
int idKurs;
printf("Jep ID e kursit: ");
scanf("%d", &idKurs);
listoStudentetNeKurs(idKurs);
break;
}
case 12: {
int idInstruktor;
printf("Jep ID e instruktorit: ");
scanf("%d", &idInstruktor);
listoKurset(idInstruktor);
break;
}
case 13: {
int idInstruktor;
printf("Jep ID e instruktorit: ");
scanf("%d", &idInstruktor);
listoFemijetEInstruktorit(idInstruktor);
break;
}
default:
printf("Zgjedhje e pavlefshme!\n");
}
printf("\nMENU\n");
printf("1. Regjistrimi i nje studenti ne sistem\n");
printf("2. Regjistrimi i nje instruktori ne sistem\n");
printf("3. Krijimi i nje kursi\n");
printf("4. Regjistrimi i nje studenti ne nje kurs\n");
printf("5. Fshirja e nje instruktori\n");
printf("6. Fshirja e nje kursi\n");
printf("7. Cregjistrimi i nje studenti\n");
printf("8. Listimi i kurseve\n");
printf("9. Listimi i studenteve\n");
printf("10. Listimi i instruktoreve\n");
printf("11. Listimi i studenteve ne nje kurs\n");
printf("12. Listimi i kurseve qe jep nje instruktor\n");

printf("13. Listimi i studentëve te nje instruktori\n");
printf("0. Dil nga programi\n");
scanf("%d", &input);
} while (input != 0);
printf("Mirupafshim!");
}
int main() {
menu();
return 0;
}
