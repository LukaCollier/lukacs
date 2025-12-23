#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

void surprise() { //fonction réalisant une surprise
  freopen("/dev/null", "w", stdout); //la commande freopen est vu sur internet
  freopen("/dev/null", "w", stderr);
  const char *surprise = "xdg-open https://www.youtube.com/watch?v=dQw4w9WgXcQ";
  system(surprise);
  freopen("/dev/tty", "w", stdout);
  freopen("/dev/tty", "w", stderr);
}
char *concat(char *s1,char *s2){ // fonction permettant de realiser la concatenation de deux chaine de caractères
  int i=0;
  int j=0;
  int lens2=strlen(s2);
  char *res=malloc(1010*sizeof(char));
  while(s1[i]!='\0'){
    res[i]=s1[i];
    i++;
  }
  while(j<lens2){
    res[i+j]=s2[j];
    j++;
  }
  res[i+j]='\0';
  return res;
}
void compileinml(char *nom){ //fonction permettant de lancer la compilation en ocaml
  freopen("/dev/null", "w", stdout); //la commande freopen est vu sur internet
  freopen("/dev/null", "w", stderr);
  char *command = concat("ocamlc temp.ml -o ", nom);
  const char *commande =command;
  int cr = system (commande);
  free(command);
  freopen("/dev/tty", "w", stdout);
  freopen("/dev/tty", "w", stderr);
}
void compileinc(char *nom){  //fonction permettant de lancer la compilation en c
  freopen("/dev/null", "w", stdout); //la commande freopen est vu sur internet
  freopen("/dev/null", "w", stderr);
  char *command = concat("gcc temp.c -o ", nom);
  const char *commande =command;
  int cr = system (commande);
  free(command);
  freopen("/dev/tty", "w", stdout);
  freopen("/dev/tty", "w", stderr);
}
// fonctions pour le grep utilisant l'algorithme de Boyer-Moore
int **badchar(char pattern[]){
  int m=strlen(pattern);
  int **table=malloc(m*sizeof(int*));
  for(int j=0;j<m;j=j+1){
    table[j]=malloc(256*sizeof(int));
    for(int c=0;c<256;c=c+1){
      table[j][c]=j+1;
    }
    for(int i=0;i<j;i=i+1){
      unsigned char t =pattern[i];
      table[j][t]=j-i;
    }
  }
  return table;
}
void free_bad_char(int **tab,int m){
  for(int i=0 ;i<m;i=i+1){
    free(tab[i]);
  }
  free(tab);
}

int search(char pattern[],char text[],int len){
  int lp=strlen(pattern);
  int lt=len;
  int cpt=0;
  int **dec =badchar(pattern);
  for(int i=0;i<=lt-lp;){
    for(int j=lp-1;j>=0;j=j-1){
      unsigned char t = text[i+j];
      if(t!=pattern[j]){
        i=i+dec[j][t];
        break;
      }
      if (j==0){
        i=i+1;
        cpt=cpt+1;
      }
    }
  }
  free_bad_char(dec,lp);
  return cpt;
}
typedef struct struct_tout { //struct realisant l'ensemble du projet d'où son nom tout (je n'ai pas eu d'idée)
  bool isnot_esc; //verifie que la touche n'est pas echap
  bool aff; //savoir si on affiche
  int x; //position en x du curseur
  int y; // position en y du curseur
  char *tab; //tableau contenant la chaine de caractère
  int car; // valeur associé au caractère
  bool is_save; // touche permettant de save
  int len; //longueur de la chaine de caractère
  bool sandr; // lancer le grep (initialement le search and replace mais manque de temps
  bool compilml; //lancer la compilation en ocaml
  bool compilc; //lancer la compilation en c
  bool mystere; //lancer le mystère
} tout;

void saveToFile(char *filename, char  *txt, int len) { //fonction permettant l'enregistrement dans un fichier
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    printw("Erreur lors de l'ouverture du fichier.\n");
    refresh();
    return;
  }
  for (int i = 0; i < len-1; i++) {
    fprintf(file, "%c", txt[i]);
  }
  fclose(file);
}

tout *createtout() {
  tout *val = malloc(sizeof(tout));
  char *tabl = malloc((COLS - 1) * (LINES - 1) * sizeof(char)); //anciennement int
  val->isnot_esc = true;
  val->aff = true;
  val->x = 0;
  val->y = 0;
  val->tab = tabl;
  val->car = 0;
  val->is_save = false;
  val->len = 0;
  val->sandr = false;
  val->compilml =false;
  return val;
}

void refreshscr() {
  refresh();
}

tout *afficherchar(tout *val, WINDOW *fen) {
  int c = getch();
  if (c == 27) {
    val->isnot_esc = false;
    val->aff = false;
    return val;
  }
  if (c == KEY_F(2)) {
    val->aff = false;
    val->mystere = true;
    return val;
  }
  if (c == KEY_F(10)) {
    val->aff = false;
    val->is_save = true;
    return val;
  }
  if (c == KEY_F(1)) {
    val->aff = false;
    val->sandr = true;
    return val;
  }
  if( c==KEY_F(8)){
    val ->aff =false;
    val ->compilml=true;
    return val;
  }
  if( c==KEY_F(5)){
    val ->aff =false;
    val ->compilc=true;
  }
  if (c == '\n') {
    val->aff = false;
    val->tab[val->len] = '\n';
    val->len =val->len + 1;
    val->x = 0;
    val->y = val->y + 1;
    wmove(fen,val->y, 0);
    refresh();
  }
  if (c == KEY_BACKSPACE) { // caractère à ne pas afficher
    if (val->x == 0) {
      if (val->y == 0) {
        mvwdelch(fen,0, 0);
      }
      else {
        mvwdelch(fen,val->y+1, val->x+1);
        val->tab[val->len-1] = '$';
        val->x = COLS - 1;
        val->y = val->y ;
        val->len =val ->len -1;
        mvwdelch(fen,val->y+1, val->x+1);
        wmove(fen,val->y+1, val->x-1);
      }
    }
    else {
      val->x = val->x - 1;
      val->tab[val->len -1] = '$';
      mvwdelch(fen,val->y+1, val->x+1);
      val->len = val ->len -1;
    }
    val->aff = false;
    val->isnot_esc = true;
  } else {
    val->x = (val->x) + 1;
    val->isnot_esc = true;
    val->aff = true;
    val->car = c;
    val->tab[val->len] = c;
    val->len = val->len + 1;
  }
  if (val->x == COLS -1){
    val->y = val->y +1;
    val->x=0;
    wmove(fen,val->y, 0);
  }
  if (val->aff) {
    mvwprintw(fen, val->y + 1, val->x, "%c", val->car);
  }
  refresh();
  return val;
}

int main(int argc, char *argv[]) {
  WINDOW *haut , *bas ;
  initscr();
  haut = subwin(stdscr, LINES-3, COLS, 0,0);
  bas =subwin(stdscr,2,COLS,LINES-3,0);
  box(haut, ACS_VLINE, ACS_HLINE);
  cbreak();
  noecho();
  keypad(stdscr, true);
  tout *va = createtout();
  while (va->isnot_esc) {
    afficherchar(va,haut);
    wrefresh(haut);
    wrefresh(bas);
    if (!va->isnot_esc) {
      break;
    }
    if (va->is_save) {
      char nom[11];
      mvwprintw(bas,1,1,"Donnez un nom de fichier en 10 caractères en comptant le .txt : ");
      echo();
      wgetnstr(bas,nom, 10); // Limitation de la longueur de la chaîne entrée
      noecho();
      saveToFile(nom, va->tab, va->len);
      werase(bas);
      wrefresh(bas);
      wprintw(bas,"Fichier sauvegardé.\n");
      wrefresh(bas);
      refreshscr();
      va->is_save = false;
    }
    if (va->sandr) {
      char recherche[1000];
      mvwprintw(bas, 1, 1, "mot rechercher : ");
      echo();
      wgetnstr(bas, recherche, 1000); // Limitation de la longueur de la chaîne entrée
      noecho();
      int cpt = search(recherche, va->tab/*, strlen(recherche)*/, va->len );
      werase(bas);
      wrefresh(bas);
      wprintw(bas, "%d occurrences de '%s' trouvé.\n", cpt, recherche);
      wrefresh(bas);
      va->sandr = false;
    }
    if (va->compilml){
      char nom[900];
      mvwprintw(bas,1,1,"Donnez un nom pour votre executable : ");
      echo();
      wgetnstr(bas,nom, 900); // Limitation de la longueur de la chaîne entrée
      noecho();
      saveToFile("temp.ml", va->tab, va->len);
      wrefresh(bas);
      compileinml(nom);
      werase(bas);
      wrefresh(bas);
      wprintw(bas,"executable crée ");
      wrefresh(bas);
      va->compilml =false;
    }
    if (va->compilc){
      char nom[900];
      mvwprintw(bas,1,1,"Donnez un nom pour votre executable : ");
      echo();
      wgetnstr(bas,nom, 900); // Limitation de la longueur de la chaîne entrée
      noecho();
      saveToFile("temp.c", va->tab, va->len);
      wrefresh(bas);
      compileinc(nom);
      werase(bas);
      wrefresh(bas);
      wprintw(bas,"executable crée ");
      wrefresh(bas);
      va->compilc =false;
    }
    if(va->mystere){
      surprise();
      va->mystere=false;
    }
  }
  keypad(stdscr, false);
  endwin();
  free(va->tab);
  free(va);
  return 0;
}
