#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** surface de dessin*/
struct Surface
{
    int width;    /// largeur
    int height;   /// hauteur
    double *data; ///< pixels
};

typedef struct
{
    double R;
    double V;
    double B;
}Couleur;

typedef struct
{
    int x;
    int y;
}Point;

typedef struct Surface SURFACE;

int clamp(int value, int min, int max)
{
    if (value < min)
        return min;
    else if (value > max)
        return max;
    else
        return value;
}
/* alloue une surface
@param s surface a construire
@param width largeur de la surface a allouer
@param height hauteur de la surface a allouer
*/
void surface(SURFACE *s, int width, int height)
{
    s->data = (double *)malloc(width * height * 3 * sizeof(double));
    if (s->data != NULL)
    {
        s->width = width;
        s->height = height;
    }
}

/** desalloue une surface
 *   @param s surface a detruire
 */
void _surface(SURFACE *s)
{
    free(s->data);
}

void fill(SURFACE *s, double value_red, double value_green, double value_blue)
{
    for (int y = 0 ; y < s->height ; ++y)
    {
        for (int x = 0 ; x < s->width ; ++x)
        {
            int lineaire = (y * s->width + x) * 3 ; // +0 =rouge, +1=vert, +2=bleu
            s->data[lineaire+0] = value_red;
            s->data[lineaire+1] = value_green;
            s->data[lineaire+2] = value_blue;
        }
    }
}

//Fonctions pour la gestion de fichier
int ppm_write(SURFACE *s, FILE *f)
{
    int max = 255;
    fprintf(f, "P3\n#_png_write\n%d %d\n%d\n", s->width, s->height, max);
    for (int y = 0 ; y < s->height ; ++y)
    {
        for (int x = 0 ; x < s->width ; ++x)
        {
            int lineaire = (y * s->width + x) * 3 ;
            fprintf(f, "%d\n", (int)(s->data[lineaire+0] * max));
            fprintf(f, "%d\n", (int)(s->data[lineaire+1] * max));
            fprintf(f, "%d\n", (int)(s->data[lineaire+2] * max));

            // clamp((int)(s->data[i] * max), 0, max));
        }
    }
    return 1;
}

/* lit, vers une surface, une image au format PGM sur un flot d'entree
@param s surface a initialiser
@param f flot d'entree
@return 0 en cas de probleme, 1 si la lecture s'est bien terminee
*/
int ppm_read(SURFACE *s, FILE *f)
{
    if (fgetc(f) != 'P')
        return 0;
    if (fgetc(f) != '3')
        return 0;
    if (fgetc(f) != '\n')
        return 0;
    char c;
    while ((c = fgetc(f)) == '#')
        while (fgetc(f) != '\n')
            ;
    ungetc(c, f);
    int width, height, max;
    if (fscanf(f, "%d%d%d", &width, &height, &max) != 3)
        return 0;
    surface(s, width, height);
    if (s->data == NULL)
        return 0;
    for (int y = 0 ; y < s->height ; ++y)
        {
            for (int x = 0 ; x < s->width ; ++x)
            {
                int value_red, value_green, value_blue;
                int lineaire=(y * s->width + x) * 3 ;
                if (fscanf(f, "%d", &value_red) != 1)
                {
                    _surface(s);
                    return 0;
                }
                if (fscanf(f, "%d", &value_green) != 1)
                {
                    _surface(s);
                    return 0;
                }
                if (fscanf(f, "%d", &value_blue) != 1)
                {
                    _surface(s);
                    return 0;
                }
                s->data[lineaire+0] = (double)value_red / max;
                s->data[lineaire+1] = (double)value_green / max;
                s->data[lineaire+2] = (double)value_blue / max;
            }
        }
    return 1;
}

//fonctions qui donne la quantité de rouge,vert ou bleu dans les pixels environnant (pour le filtre)
double color_qt(SURFACE *surf,int x, int y, int w, int couleur,int nb) //nb c'est le nombre de pixel a remplir
{
    double color;

    if(nb==9)
    {
        color=surf->data[3*((y-1)*w + x-1)+couleur]+surf->data[3*((y)*w + x-1)+couleur]+surf->data[3*((y+1)*w + x-1)+couleur]
             +surf->data[3*((y-1)*w + x)+couleur]  +surf->data[3*((y)*w + x)+couleur]  +surf->data[3*((y+1)*w + x)+couleur]
             +surf->data[3*((y-1)*w + x+1)+couleur]+surf->data[3*((y)*w + x+1)+couleur]+surf->data[3*((y+1)*w + x+1)+couleur];

    }
    else if(nb==6 && (y==0))
    {
        color=surf->data[3*((y)*w + x-1)+couleur]+surf->data[3*((y+1)*w + x-1)+couleur]
            +surf->data[3*((y)*w + x)+couleur]  +surf->data[3*((y+1)*w + x)+couleur]
            +surf->data[3*((y)*w + x+1)+couleur]+surf->data[3*((y+1)*w + x+1)+couleur];
    }
    else if(nb==6 && (x==0))
    {
        color=surf->data[3*((y-1)*w + x)+couleur]  +surf->data[3*((y)*w + x)+couleur]  +surf->data[3*((y+1)*w + x)+couleur]
             +surf->data[3*((y-1)*w + x+1)+couleur]+surf->data[3*((y)*w + x+1)+couleur]+surf->data[3*((y+1)*w + x+1)+couleur];
    }
    else if(nb==6 && (x==surf->width-1))
    {
        color=surf->data[3*((y-1)*w + x-1)+couleur]+surf->data[3*((y)*w + x-1)+couleur]+surf->data[3*((y+1)*w + x-1)+couleur]
             +surf->data[3*((y-1)*w + x)+couleur]  +surf->data[3*((y)*w + x)+couleur]  +surf->data[3*((y+1)*w + x)+couleur];
    }
    else if(nb==6 && (y==surf->height-1))
    {
        color=surf->data[3*((y-1)*w + x-1)+couleur]+surf->data[3*((y)*w + x-1)+couleur]
             +surf->data[3*((y-1)*w + x)+couleur]  +surf->data[3*((y)*w + x)+couleur]
             +surf->data[3*((y-1)*w + x+1)+couleur]+surf->data[3*((y)*w + x+1)+couleur];
    }

    else if(nb==4 && (x==0)&&(y==0))
    {
        color=surf->data[3*((y)*w + x)+couleur]  +surf->data[3*((y+1)*w + x)+couleur]
             +surf->data[3*((y)*w + x+1)+couleur]+surf->data[3*((y+1)*w + x+1)+couleur];
    }
    else if(nb==4 && (x==surf->width-1)&&(y==0))
    {
        color=surf->data[3*((y)*w + x-1)+couleur]+surf->data[3*((y+1)*w + x-1)+couleur]
            +surf->data[3*((y)*w + x)+couleur]   +surf->data[3*((y+1)*w + x)+couleur];
    }
    else if(nb==4 && (x==0)&&(y=surf->height-1))
    {
        color=surf->data[3*((y-1)*w + x)+couleur]  +surf->data[3*((y)*w + x)+couleur]
             +surf->data[3*((y-1)*w + x+1)+couleur]+surf->data[3*((y)*w + x+1)];
    }
    else if(nb==4 && (x==surf->width-1)&&(y==surf->height-1))
    {
        color=surf->data[3*((y-1)*w + x-1)+couleur]+surf->data[3*((y)*w + x-1)+couleur]
            +surf->data[3*((y-1)*w + x)+couleur]   +surf->data[3*((y)*w + x)+couleur];
    }

    return color;
}

//rempli la nouvelle surface selon la moyenne de couleur presente en vert, bleu, rouge
void pixel_mix(SURFACE *s,int x, int y, int w, int couleur, double color_qt, int nb)
{
    int lineaire = (y * w + x) * 3 ;
    double moyenne=color_qt/nb;
    s->data[lineaire +couleur]=moyenne;
}

// filtre
 void filtre(SURFACE *surf, SURFACE *surf3)
 {
    int h=surf->height;
    int w=surf->width;
    for (int y = 0 ; y < h ; ++y)
    {
        for (int x = 0 ; x < w ; ++x)
        {
            int nb; //le nombre de pixel a comparer
            if(((x==0) && (y==0))||((x==0) && (y==h-1))||((x==w-1) && (y==0))||((x==w-1) && (y==h-1)))
            {
                nb=4;

                //on fait les moyennes des couleurs ->faire une fonction parce que c repetitif (flemme ici)
                double rouge=color_qt(surf,x,y,w,0,nb);
                double vert=color_qt(surf,x,y,w,1,nb);
                double bleu=color_qt(surf,x,y,w,2,nb);

                //on rempli le pixel avec les moyennes de couleurs
                pixel_mix(surf3,x,y,w,0,rouge,nb);
                pixel_mix(surf3,x,y,w,1,vert,nb);
                pixel_mix(surf3,x,y,w,2,bleu,nb);

            }
            else if (((x==0)&&(y>0)&&(y<=h-1))||((y==0)&&(x>0)&&(x<=w-1))||((x==w-1)&&(y>0)&&(y<=h-1))||((y==h-1)&&(x>0)&&(x<=w-1)))
            {
                nb=6;
                //on fait les moyennes des couleurs
                double rouge=color_qt(surf,x,y,w,0,nb);
                double vert=color_qt(surf,x,y,w,1,nb);
                double bleu=color_qt(surf,x,y,w,2,nb);

                //on rempli le pixel avec les moyennes de couleurs
                pixel_mix(surf3,x,y,w,0,rouge,nb);
                pixel_mix(surf3,x,y,w,1,vert,nb);
                pixel_mix(surf3,x,y,w,2,bleu,nb);

            }
            else if((y>0)&&(x>0)&&(y<=h-1)&&(x<=w-1))
            {
                nb=9;
                //on fait les moyennes des couleurs
                double rouge=color_qt(surf,x,y,w,0,nb);
                double vert=color_qt(surf,x,y,w,1,nb);
                double bleu=color_qt(surf,x,y,w,2,nb);

                //on rempli le pixel avec les moyennes de couleurs
                pixel_mix(surf3,x,y,w,0,rouge,nb);
                pixel_mix(surf3,x,y,w,1,vert,nb);
                pixel_mix(surf3,x,y,w,2,bleu,nb);
            }
        }

    }
 }

//pas besoin de fonction
double pourcentage_couleur(int x0, int x1, int endroit)
{
    double p=(double)(endroit-x0)/(double)(x1-x0);
    return p;

}

void degrade_ligne(SURFACE *s, int x,int w, int y0, int y1, Couleur couleur0,Couleur couleur1)
{
    if(y1>=y0)
    {
        for (int y=y1/2; y>=y0; y--)
        {
            double pourcentage_y0=pourcentage_couleur(y0,y1,y);
            double pourcentage_y1=pourcentage_couleur(y1,y0,y);
            s->data[(y * w + x) * 3+ 0]=(pourcentage_y1*couleur0.R+pourcentage_y0*couleur1.R);
            s->data[(y * w + x) * 3+ 1]=(pourcentage_y1*couleur0.V+pourcentage_y0*couleur1.V);
            s->data[(y * w + x) * 3+ 2]=(pourcentage_y1*couleur0.B+pourcentage_y0*couleur1.B);

        }
        for (int y=y1/2; y<=y1; y++)
        {
            double pourcentage_y0=pourcentage_couleur(y0,y1,y);
            double pourcentage_y1=pourcentage_couleur(y1,y0,y);
            s->data[(y * w + x) * 3+ 0]=(pourcentage_y0*couleur1.R+pourcentage_y1*couleur0.R);
            s->data[(y * w + x) * 3+ 1]=(pourcentage_y0*couleur1.V+pourcentage_y1*couleur0.V);
            s->data[(y * w + x) * 3+ 2]=(pourcentage_y0*couleur1.B+pourcentage_y1*couleur0.B);
        }
    }
}

//les algos d'une file:
typedef struct Element Element;
struct Element
{
    int x;
    int y;
    Element *suivant;
};

typedef struct File File;
struct File
{
    Element *tete;
    Element *queue;
};

File creer_file()
{
    File *file;
    file = (File *)malloc(sizeof(File));
    file->tete=NULL;
    file->queue=NULL;

    return *file;
}

int file_vide(File f)
{
   if(f.tete==NULL)
   {
       return 1;
   }
   return 0;
}

void enfile(File *f, int x, int y)
{
    Element *new_element=(Element *)malloc(sizeof(Element));

    new_element->x=x;
    new_element->y=y;
    new_element->suivant=NULL; //car le suivant c'est le dernier de la file donc il pointe vers null

    //cas ou la file est vide
    if(file_vide(*f))
    {
        //il n'y a qu'un seul element dans la file donc la tete=la queue
        f->tete=new_element;
        f->queue=new_element;
    }
    //cas ou la file n'est pas vide
    else
    {
        f->queue->suivant=new_element;
        f->queue=new_element;
    }

}

void tete(File f, int *x, int *y)
{
    *x=f.tete->x;
    *y=f.tete->y;
}

void defile(File *f)
{
    if (f->tete != NULL)
    {
        Element *element= f->tete;
        f->tete=element->suivant;
        free(element);//on libere la memoire apres avoir utilisé cette copie de la tete de la file

    }
}

int inside_file(File f, int x, int y)
{
    //retourne 0 si le couple (x,y) n'est pas déjà dans la file et 1 si c'est deja contenu dans la file
    if(!file_vide(f))
    {
        Element *p=f.tete;
        while(p!=NULL)
        {
            if(p->x==x && p->y==y)
            {
                return 1;
            }
            else{p=p->suivant;}
        }
        free(p);
    }
    return 0;
}

void print_file(File *f)
{
    if (file_vide(*f))
    {
        printf("[ vide ]");
        exit(1);
    }
    Element *actuel = f->tete;

    printf("[ ");
    while (actuel != NULL)
    {
        printf("(%d,%d) ", actuel->x, actuel->y);
        actuel = actuel->suivant;
    }
    printf(" ]");
    printf("\n");
    free(actuel);

}

int accessible(SURFACE *s,int x, int y,Couleur replace_color)
{
    //fonction accessible qui retourne 1 si la case à parcourir est accessible selon la couleur et 0 sinon
    int lineaire = (y * s->width + x) * 3 ;
    if((s->data[lineaire+0]==replace_color.R) && (s->data[lineaire+1]==replace_color.V)  && (s->data[lineaire+2]==replace_color.B))
    {
        return 0;
    }
    return 1;
}

void color(SURFACE *s, int x, int y,Couleur replace_color )
{
    //fonction qui colore un pixel avec la couleur souhaitée
    int lineaire = (y * s->width + x) * 3 ;
    s->data[lineaire+0]=replace_color.R;
    s->data[lineaire+1]=replace_color.V;
    s->data[lineaire+2]=replace_color.B;
}

int point_contour(SURFACE *s,int x,int y,Couleur replace_color)
{
    //fonction qui retourne 1 si x1,y1 est un point du contour de la figure
    if(accessible(s,x,y,replace_color)==0)
    {
        return 1;
    }
    return 0;
}

void remplissage(SURFACE *s, SURFACE *s2,Point p0,Couleur replace_color)
{
    /*remplissage d'une forme selon une zone : (x0;y0) les coordonnées en haut à gauche
    et (x1;y1) celles en bas à droite
    autre idee on donne p le centre de la figure
    */
    File f=creer_file();
    int x=p0.x, y=p0.y;
    int a,b;
    enfile(&f,x,y);
    do{

            //si on atteint un pixel deja colorié on defile
            if(!(accessible(s,x,y,replace_color)))
            {
                a=x;
                b=y;
                tete(f,&a,&b);
                //on vérifie que le point n'appartient pas au contour avant d'enregistrer ses coordonnées en x et y, sinon on va sortir de la figure
                if(!point_contour(s2,a,b,replace_color)){x=a;y=b;}
                defile(&f);
            }

            //on verifie que chaque case à côté de la case courante est disponible et la place dans la file si oui
            if(accessible(s,x,y,replace_color))
            {
                if (!inside_file(f,x,y)){enfile(&f,x,y);}
                color(s,x,y,replace_color);
            }
            if(accessible(s,x+1,y,replace_color))
            {
                if (!inside_file(f,x+1,y)){enfile(&f,x+1,y);}
            }
            if(accessible(s,x,y+1,replace_color))
            {
                if(!inside_file(f,x,y+1)){enfile(&f,x,y+1);}
            }
            if(accessible(s,x,y-1,replace_color))
            {
                if (!inside_file(f,x,y-1)){enfile(&f,x,y-1);}
            }
            if(accessible(s,x-1,y,replace_color))
            {
                if (!inside_file(f,x-1,y)){enfile(&f,x-1,y);}
            }

            do{
                a=x;
                b=y;
                tete(f,&a,&b);
                if(!point_contour(s2,a,b,replace_color)){x=a;y=b;}
                defile(&f);
            }while(!accessible(s,x,y,replace_color) && !file_vide(f));
    }while(!(file_vide(f)));
}

int lineaire(int x, int y, int w)
{
    return ((y * w + x) * 3);
}

void tracer_ligne(SURFACE *s, Point p1, Point p2, Couleur rgb)
{
    int dx = p2.x - p1.x, dy = p2.y - p1.y;
    if(dx>dy){
        double a = (double)dy / (double)dx;
        double b = p1.y - a * p1.x;
        if(p1.x<=p2.x){
            for(int x = p1.x; x<=p2.x ; x++)
            {
                int y = (int)(a*x+b);
                s->data[lineaire(x,y,s->width) + 0] = rgb.R;
                s->data[lineaire(x,y,s->width) + 1] = rgb.V;
                s->data[lineaire(x,y,s->width) + 2] = rgb.B;
            }
        }
        else{
            for(int x = p2.x; x<=p1.x ; x++)
            {
                int y = (int)(a*x+b);
                s->data[lineaire(x,y,s->width) + 0] = rgb.R;
                s->data[lineaire(x,y,s->width) + 1] = rgb.V;
                s->data[lineaire(x,y,s->width) + 2] = rgb.B;
            }
        }

    }
    else{
        double a = (double)dx / (double)dy;
        double b = p1.x - a * p1.y;
        if(p1.x<=p2.x){
            for(int y = p1.y; y <= p2.y ; y++)
            {
                int x = (int)(a*y +b);
                s->data[lineaire(x,y,s->width) + 0] = rgb.R;
                s->data[lineaire(x,y,s->width) + 1] = rgb.V;
                s->data[lineaire(x,y,s->width) + 2] = rgb.B;
            }
        }
        else{
            for(int y = p2.y; y <= p1.y ; y++)
            {
                int x = (int)(a*y +b);
                s->data[lineaire(x,y,s->width) + 0] = rgb.R;
                s->data[lineaire(x,y,s->width) + 1] = rgb.V;
                s->data[lineaire(x,y,s->width) + 2] = rgb.B;
            }
        }

    }
}

void triangle(SURFACE *s, Point p1, Point p2, Point p3, Couleur rgb)
{
    tracer_ligne(s, p1, p2, rgb);
    tracer_ligne(s, p2, p3, rgb);
    tracer_ligne(s, p3, p1, rgb);
}

void rectangle(SURFACE *s, Point p1, Point p2, Point p3, Point p4, Couleur rgb)
{
    tracer_ligne(s, p2, p1, rgb);
    tracer_ligne(s, p2, p3, rgb);
    tracer_ligne(s, p3, p4, rgb);
    tracer_ligne(s, p1, p4, rgb);
}

void rectangle_diagonal(SURFACE *s, Point p1, Point p2, Point p3, Point p4, Couleur rgb)
{
    bezier(s, p1, p1, p2 ,p2, rgb);
    bezier(s, p2, p2, p3 ,p3, rgb);
    bezier(s, p3, p3, p4 ,p4, rgb);
    bezier(s, p4, p4, p1 ,p1, rgb);
}

void cercle(SURFACE *s, int r, Point pos, Couleur rgb)
{
    for(double t = 1/(double)r; t<2*3.14; t = t + 1/(double)r)
    {
        int x = (int)(pos.x + r*cos(t));
        int y = (int)(pos.y + r*sin(t));
        color(s, x, y, rgb);
    }
}

void bezier(SURFACE *s,Point p0,Point p1,Point p2,Point p3, Couleur couleur)
{
    int x,y;
    for(double t = 0; t <= 1; t = t + 0.001)
    {
        x = p0.x*pow(1-t,3) + p1.x*3*t*pow(1-t,2) + p2.x*3*pow(t,2)*(1-t) + p3.x*pow(t,3);
        y = p0.y*pow(1-t,3) + p1.y*3*t*pow(1-t,2) + p2.y*3*pow(t,2)*(1-t) + p3.y*pow(t,3);
        color(s,x,y,couleur);
    }

}

/**Elements du decor*/

void coucher_soleil(SURFACE *s, Couleur rgb1, Couleur rgb2, Couleur rgb3)
{
    for (int y = 0 ; y < s->height ; y++)
    {
        for (int x = 0 ; x < s->width ; x++)
        {
            {

                Point p6={0,561}, p7={707,740};
                //on degrade chaque ligne avec un melange des 2 couleurs et selon des pourcentages
                degrade_ligne(s,x,s->width,0,160,rgb1,rgb2);
                degrade_ligne(s,x,s->width,161,320,rgb2,rgb3);

            }
        }
    }
}

void dessine_soleil(SURFACE *s, SURFACE *s2, int r, Couleur soleil) //avec r le rayon du cercle
{
    //trace le cercle
    double t = 0;
    int x =(s->width/2)-r, y = 320 ;
    int i =(s->width/2)-r , j =320 ;
    Point p;
    p.x=x+r/2;
    p.y=y-r/3;

    while(t <= 2*M_PI)
    {
        color(s2,x,y,soleil);
        color(s,x,y,soleil);
        t = t + 0.001;
        x = (floor(r*cos(t))) + i + r;
        y = (floor(r*sin(t))) + j;
    }
    //rempli le cercle
    remplissage(s, s2, p, soleil);
}

void sable(SURFACE *s, SURFACE *s1)
{
    //On prepare les couleurs du sable pour creer de la texture
    Couleur sable_clair = {0.9216, 0.8902, 0.4510};
    Couleur sable_fonce = {0.8039, 0.7765, 0.3922};
    Couleur jaune_orange = {0.9372, 0.8117, 0.3020};

    //on parcourt la zone de sable
    for(int x = 0; x<s->width; ++x)
    {
        for(int y = 561; y<s->height; ++y)
        {
            //On prend un coefficient aleatoirement pour decider de la couleur du pixel
            // similitude avec la creation de bruit
            int coeff_col = rand()%4;
            if(coeff_col == 0)
            {
                color(s,x,y,sable_clair);
            }
            else{
                if(coeff_col == 1)
                {
                    color(s,x,y,jaune_orange);
                }
                else{
                    color(s,x,y,sable_fonce);
                }
            }
        }
    }
}

void mer(SURFACE *s,SURFACE *s2, Point p1, Point p2, int longueur_soleil,Couleur rgb,Couleur rgb2, Couleur rgb3)
{
    //p1 est le point de départ de la courbure et p2 l'arrivée
    Point a,b,c,d;

    //on calcule l'hypothenuse en simulant un triangle rectangle entre p1 et p2 pour pouvoir séparer cette longueur en 4 parties égales.
    //Cela nous permet d'obtenir 3 points pour effectuer les courbures. Nous allons alors utiliser 2 fois bezier ce qui nous donnera 4 points de courbures en tout.
    //la variable hypo repésente la longueur de l'hypothénuse
    //la variable distance représente la valeur de x pour chaque point de l'hypothenuse

    double hypo;
    hypo=sqrt((p2.x-p1.x)*(p2.x-p1.x)+(p2.y-p1.y)*(p2.y-p1.y));
    int distance_x=(int)(hypo/4);
    int distance_y=(int)((p2.y-p1.y)/4);

    Point p3,p4,p5;
    p3.x=p1.x + distance_x;
    p3.y=p1.y + distance_y;
    p4.x=p3.x + distance_x;
    p4.y=p3.y + distance_y;
    p5.x=p4.x + distance_x;
    p5.y=p4.y + distance_y;

    //pour les deux premières courbures
    a.x=p1.x + distance_x/2;
    a.y=p1.y + distance_y*2;
    b.x=p3.x + distance_x/2;
    b.y=p3.y - distance_y*2;
    bezier(s,p1,a,b,p4,rgb);

    //pour les deux autres courbures
    c.x=p4.x + distance_x/2;
    c.y=p4.y + distance_y*2;
    d.x=p5.x + distance_x/2;
    d.y=p5.y - distance_y*2;

    bezier(s,p4,c,d,p2,rgb);

    //ensuite on fait le contour total de la mer selon l'emplacement du couché de soleil
    Point soleil_gauche,soleil_droite;
    soleil_gauche.x=0;
    soleil_gauche.y=longueur_soleil;
    soleil_droite.x=s->width-1;
    soleil_droite.y=longueur_soleil;

    tracer_ligne(s,soleil_gauche,p1,rgb);
    tracer_ligne(s,soleil_gauche,soleil_droite,rgb);
    tracer_ligne(s,soleil_droite,p2,rgb);

    tracer_ligne(s2,soleil_gauche,p1,rgb);
    tracer_ligne(s2,soleil_gauche,soleil_droite,rgb);
    tracer_ligne(s2,soleil_droite,p2,rgb);

    Point p7;
    p7.x=p1.x+1;
    p7.y=p1.y-1;

    remplissage(s,s2,p7,rgb);

   //l'ecume
    bezier(s,p1,a,b,p4,rgb2);
    bezier(s,p4,c,d,p2,rgb2);
    //nouveaux points pour tracer la courbure pour l'ecume avec un décalage de 30 sur l'axe des ordonnees
    Point p8,p9;
    p8.x=p1.x;
    p8.y=p1.y+30;
    p9.x=p2.x;
    p9.y=p2.y+30;

    //et il faut le milieu de la courbe p8 p9
    Point p10;
    p10.x=p4.x;
    p10.y=p4.y+30;

    bezier(s,p8,a,b,p10,rgb2);
    bezier(s,p10,c,d,p9,rgb2);

    tracer_ligne(s,p1,p8,rgb2);
    tracer_ligne(s,p2,p9,rgb2);

    tracer_ligne(s2,p1,p8,rgb2);
    tracer_ligne(s2,p2,p9,rgb2);


    //on reinitiliase les coordonnees du point de remplissage p7
    p7.x=289;//p1.x+1;
    p7.y=601;//p1.y+10;

    remplissage(s,s2,p7,rgb2);

    //l'ecume bis
    bezier(s,p1,a,b,p4,rgb3);
    bezier(s,p4,c,d,p2,rgb3);
    //nouveaux points pour tracer la courbure pour l'ecume avec un décalage de -30 sur l'axe des ordonnees
    p8.x=p1.x;
    p8.y=p1.y-60;
    p9.x=p2.x;
    p9.y=p2.y-60;

    //et il faut le milieu de la courbe p8 p9
    p10.x=p4.x;
    p10.y=p4.y-60;

    bezier(s,p8,a,b,p10,rgb3);
    bezier(s,p10,c,d,p9,rgb3);

    tracer_ligne(s,p8,p1,rgb3);
    tracer_ligne(s,p9,p2,rgb3);

    tracer_ligne(s2,p8,p1,rgb3);
    tracer_ligne(s2,p9,p2,rgb3);
    //on reinitiliase les coordonnees du point de remplissage p7
    p7.x=351;//p1.x+1;
    p7.y=616;//p1.y+10;

    remplissage(s,s2,p7,rgb3);


}

void poisson(SURFACE *s, SURFACE *s2, Point pos, Couleur rgb, double taille, int orientation)
{
    /*dessine un poisson a la position pos de la couleur RGB de taille taille vers la droite (orientation = 1)
    ou vers la gauche(orientation = -1)*/
    Point a,b;

    //On trace le contour du poisson
    a.x = pos.x + orientation*taille*2;
    a.y = pos.y + taille;
    b.x = pos.x + orientation*taille*2;
    b.y = pos.y - taille;
    bezier(s, pos, a, b, pos, rgb);
    a.x = pos.x - orientation*taille/3;
    a.y = pos.y - taille/3;
    b.x = pos.x - orientation*taille/3;
    b.y = pos.y + taille/3;
    triangle(s, pos, a, b, rgb);

    //remplissage du poisson
    pos.x += orientation*taille;
    remplissage(s, s2, pos, rgb);
    pos.x = a.x + orientation*1;
    remplissage(s, s2, pos, rgb);
}

void poissons(SURFACE *s, SURFACE *s2)
{
    Couleur rouge_poisson = {0.6157, 0.1372, 0.1098};
    Couleur orange_poisson = {0.8039, 0.5373, 0};
    Couleur magenta = {0.7294, 0.1412, 0.5922};

    //Poissons vers la droite
    Point pos = {500, 500};
    double taille = 12;
    poisson(s, s2, pos, magenta, taille, 1);
    pos.x = 445;
    pos.y = 400;
    taille = 11;
    poisson(s, s2, pos, orange_poisson, taille, 1);
    pos.x = 140;
    pos.y = 344;
    taille = 10;
    poisson(s, s2, pos, magenta, taille, 1);
    pos.x = 199;
    pos.y = 521;
    taille = 15;
    poisson(s, s2, pos, orange_poisson, taille, 1);
    pos.x = 336;
    pos.y = 363;
    taille = 9;
    poisson(s, s2, pos, magenta, taille, 1);

    //Poissons vers la gauche
    pos.x = 100;
    pos.y = 440;
    taille = 12;
    poisson(s, s2, pos, rouge_poisson, taille, -1);
    pos.x = 378;
    pos.y = 471;
    taille = 13;
    poisson(s, s2, pos, rouge_poisson, taille, -1);
    pos.x = 552;
    pos.y = 347;
    taille = 9;
    poisson(s, s2, pos, rouge_poisson, taille, -1);
    pos.x = 682;
    pos.y = 580;
    taille = 14;
    poisson(s, s2, pos, orange_poisson, taille, -1);
    pos.x = 655;
    pos.y = 413;
    taille = 12;
    poisson(s, s2, pos, magenta, taille, -1);
}

void nuage(SURFACE *s, SURFACE *s2, Point pos, Couleur rgb)
{
    //on dessine les nuages en dessinant plusieurs arcs de cercle qui vont finir par creer une forme fermee
    Point p1, p2, p3, p4;

    //arc 1
    p1.x = pos.x - 30;
    p1.y = pos.y - 25;
    p2.x = pos.x - 28;
    p2.y = pos.y - 38;
    p3.x = pos.x + 28;
    p3.y = pos.y - 38;
    p4.x = pos.x + 30;
    p4.y = pos.y - 15;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    //arc 2
    p1.x = pos.x + 30;
    p1.y = pos.y - 15;
    p2.x = pos.x + 65;
    p2.y = pos.y - 15;
    p3.x = pos.x + 75;
    p3.y = pos.y + 18;
    p4.x = pos.x + 50;
    p4.y = pos.y + 20;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    //arc 3
    p1.x = pos.x + 50;
    p1.y = pos.y + 20;
    p2.x = pos.x + 40;
    p2.y = pos.y + 37;
    p3.x = pos.x + 15;
    p3.y = pos.y + 37;
    p4.x = pos.x + 15;
    p4.y = pos.y + 25;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    //arc 4
    p1.x = pos.x + 15;
    p1.y = pos.y + 25;
    p2.x = pos.x + 0;
    p2.y = pos.y + 37;
    p3.x = pos.x - 22;
    p3.y = pos.y + 40;
    p4.x = pos.x - 20;
    p4.y = pos.y + 27;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    //arc 5
    p1.x = pos.x - 20;
    p1.y = pos.y + 27;
    p2.x = pos.x - 30;
    p2.y = pos.y + 37;
    p3.x = pos.x - 55;
    p3.y = pos.y + 37;
    p4.x = pos.x -60;
    p4.y = pos.y + 15;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    //arc 6
    p1.x = pos.x - 60;
    p1.y = pos.y + 15;
    p2.x = pos.x - 75;
    p2.y = pos.y + 7;
    p3.x = pos.x - 75;
    p3.y = pos.y - 5;
    p4.x = pos.x - 50;
    p4.y = pos.y - 10;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    //arc 7
    p1.x = pos.x - 50;
    p1.y = pos.y - 10;
    p2.x = pos.x - 50;
    p2.y = pos.y - 25;
    p3.x = pos.x - 35;
    p3.y = pos.y - 25;
    p4.x = pos.x - 30;
    p4.y = pos.y - 25;
    bezier(s, p1, p2, p3, p4, rgb);
    bezier(s2, p1, p2, p3, p4, rgb);

    remplissage(s, s2, pos, rgb);
}

void ciel_nuages(SURFACE *s, SURFACE *s2)
{
    Couleur rose = {1, 0.7490, 0.9059};
    Couleur rose_clair = {1, 0.8471, 0.9451};
    Couleur blanc = {1, 1, 1};

    Point pos = {190, 65};
    nuage(s, s2, pos, rose);

    pos.x = 80;
    pos.y = 75;
    nuage(s, s2, pos, rose_clair);

    pos.x = 135;
    pos.y = 95;
    nuage(s, s2, pos, blanc);
}

void ballon(SURFACE *s, SURFACE *s2, Point pos, int rayon)
{
    Couleur blanc = {1, 1, 1};
    Couleur rouge = {0.8824, 0, 0};
    Couleur gris = {0.6314, 0.6314, 0.6314};
    cercle(s2, rayon, pos, blanc);
    remplissage(s, s2, pos, blanc);

    //Pour la bande rouge
    Point top_ballon = {pos.x, pos.y - rayon + 1};
    Point bottom_ballon = {pos.x, pos.y  + rayon - 1};
    Point p1 = {pos.x - rayon*3/4, pos.y -rayon/2};
    Point p2 = {pos.x - rayon*3/4, pos.y +rayon/2};
    bezier(s, top_ballon, p1, p2, bottom_ballon, rouge);
    p1.x = pos.x + rayon*3/4;
    p1.y = pos.y - rayon / 2;
    p2.x = pos.x + rayon*3/4;
    p2.y = pos.y + rayon / 2;
    bezier(s, top_ballon, p1, p2, bottom_ballon, rouge);
    remplissage(s, s2, pos, rouge);

    //Pour les ovales aux extremites du ballon
    cercle(s2, rayon, pos, blanc);
    Point p3, p4;

    p1.x = pos.x - rayon*cos(-M_PI*4/10);
    p1.y = pos.y + rayon*sin(-M_PI*4/10);
    p2.x = pos.x + rayon*cos(-M_PI*4/10);
    p2.y = pos.y + rayon*sin(-M_PI*4/10);
    p3.x = p1.x;
    p3.y = p1.y + rayon/10;
    p4.x = p2.x;
    p4.y = p2.y + rayon/10;
    top_ballon.y += 1;
    bezier(s2, p1, p3, p4, p2, blanc);
    remplissage(s, s2, top_ballon, blanc);
    bezier(s, p1, p3, p4, p2, gris);

    p1.x = pos.x - rayon*cos(-M_PI*4/10);
    p1.y = pos.y - rayon*sin(-M_PI*4/10);
    p2.x = pos.x + rayon*cos(-M_PI*4/10);
    p2.y = pos.y - rayon*sin(-M_PI*4/10);
    p3.x = p1.x;
    p3.y = p1.y - rayon/10;
    p4.x = p2.x;
    p4.y = p2.y - rayon/10;
    bottom_ballon.y -= 1;
    bezier(s2, p1, p3, p4, p2, blanc);
    remplissage(s, s2, bottom_ballon, blanc);
    bezier(s, p1, p3, p4, p2, gris);
}

void bateau(SURFACE *s,SURFACE *s2, Point p1, Point p2,Couleur coque,Couleur voile,Couleur mat, Couleur ombre)
{
    /*p1 est l'extremité gauche du bateau et p2 est l'extremité droite du bateau
    (et le mas est de meme longueur que p2-p1)*/

    int d=p2.x-p1.x;
    Point p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13;

    //points de courbure
    Point c1,c2,c3,c4;

    //les points de la coque
    p11.x=p1.x+(int)(d/5);
    p11.y=p1.y+(int)(d/4);
    p12.x=p2.x-(int)(d/10);
    p12.y=p11.y;
    c1.x=p1.x + (p11.x-p1.x)/2;
    c1.y=p1.y + 2*(p11.y-p1.y)/3;
    c2.x=p2.x - (p2.x-p12.x)/2;
    c2.y=p2.y + 2*(p12.y-p2.y)/3;

    tracer_ligne(s,p1,p2,coque);
    tracer_ligne(s,p11,p12,coque);
    bezier(s,p1,c1,c1,p11,coque);
    bezier(s,p12,c2,c2,p2,coque);

    tracer_ligne(s2,p1,p2,coque);
    tracer_ligne(s2,p11,p12,coque);
    bezier(s2,p1,c1,c1,p11,coque);
    bezier(s2,p12,c2,c2,p2,coque);
    Point p15;
    p15.x=p11.x;
    p15.y=p11.y-(p11.y-p1.y)/3;

    remplissage(s,s2,p15,coque);

    //les points du mat
    p7.x=p1.x+(int)(d/1.5);
    p7.y=p1.y-1;
    p4.x=p7.x-(int)(d/23);
    p4.y=p1.y-1;
    p5.x=p4.x;
    p5.y=p4.y-d/1.5;
    p6.x=p7.x;
    p6.y=p7.y-d/1.5;

    rectangle(s,p4,p5,p6,p7,mat);
    rectangle(s2,p4,p5,p6,p7,mat);

    Point p16;
    p16.x=p4.x+(p7.x-p4.x)/2;
    p16.y=p4.y-(p4.y-p5.y)/2;
    remplissage(s,s2,p16,mat);

    //les points de la grand voile
    p8.x=p1.x+(int)(d/2.5);
    p8.y=p5.y-d/10;
    p9.x=p1.x;
    p9.y=p1.y-(int)(d/7);
    p10.x=p4.x;
    p10.y=p9.y;
    Point p14;
    p14.x=p5.x;
    p14.y=p5.y+d/10;

    c3.x=p9.x + (p10.x-p9.x)/2;
    c3.y=p10.y -((p10.y-p6.y)/6);

    bezier(s,p8,p8,p14,p14,voile);
    tracer_ligne(s,p14,p10,voile);
    bezier(s,p9,p9,p8,p8,voile);
    bezier(s,p9,c3,c3,p10,voile);

    bezier(s2,p8,p8,p14,p14,voile);
    tracer_ligne(s2,p14,p10,voile);
    bezier(s2,p9,p9,p8,p8,voile);
    bezier(s2,p9,c3,c3,p10,voile);

    Point p17;
    p17.x=p8.x-(p8.x-p11.x);
    p17.y=p8.y+(p9.y-p8.y)/1.85;
    remplissage(s,s2,p17,voile);

    //les points du phoque
    p3.x=p2.x;
    p3.y=p9.y;
    p13.x=p7.x;
    p13.y=p9.y;

    c4.x=p13.x + (p3.x-p13.x)/2;
    c4.y=p3.y -((p13.y-p6.y)/6);

    tracer_ligne(s,p6,p13,voile);
    bezier(s,p6,p6,p3,p3,voile);
    bezier(s,p13,c4,c4,p3,voile);

    tracer_ligne(s2,p6,p13,voile);
    bezier(s2,p6,p6,p3,p3,voile);
    bezier(s2,p13,c4,c4,p3,voile);

    Point p18;
    p18.x=p6.x+(p3.x-p13.x)/2.22;
    p18.y=p13.y-(p13.y-p6.y)/2.2;
    remplissage(s,s2,p18,voile);
}

void serviette(SURFACE *s, SURFACE *s2, Point pos, Couleur c)
{
    //fond uni
    Point p1, p2;
    p1 = pos;
    p2.x = p1.x + 90;
    p2.y = p1.y + 36;
    bezier(s, p1, p1, p2, p2, c);
    p1.x -= 45;
    p1.y += 170;
    bezier(s, p1, p1, p2, p2, c);
    p2.x = p1.x - 90;
    p2.y = p1.y - 36;
    bezier(s, p1, p1, p2, p2, c);
    p1 = pos;
    bezier(s, p1, p1, p2, p2, c);
    p1.y += 1;
    remplissage(s, s2, p1, c);
}

void oiseau(SURFACE *s, SURFACE *s2, Point pos, int h)
{
    Couleur c = {0.4, 0.4, 0.6};

    //On prepare les points pour tracer le dessous de l oiseau a droite et gauche
    Point p1d = {pos.x + h/8, pos.y};
    Point p1g = {pos.x - h/8, p1d.y};
    Point p2d = {pos.x + h/7, pos.y - h/2};
    Point p2g = {pos.x - h/7, p2d.y};
    Point p3d = {pos.x + h *6/5, pos.y - h};
    Point p3g = {pos.x - h *6/5, p3d.y};

    bezier(s, pos, p1d, p2d, p3d, c);
    bezier(s, pos, p1g, p2g, p3g, c);

    //On s occupe du dessus
    Point p0 = {pos.x, pos.y - 4};
    p1d.y = (p0.y + p3d.y)/2;
    p1g.y = p1d.y;
    p2d.x = pos.x + h/2 ;
    p2g.x = pos.x - h/2 ;
    p2d.y = p3d.y;
    p2g.y = p2d.y;

    bezier(s2, p0, p1d, p2d, p3d, c);
    bezier(s2, p0, p1g, p2g, p3g, c);

    //remplissage
    p0.y += 1;
    remplissage(s, s2, p0, c);
}

void arc_tronc_palmier(SURFACE *s, SURFACE *s2, Point pG, Point pD)
{
    // dessine les arcs du tronc du palmier de gauche (Point pG) à droite (Point pD)
    Couleur brun_fonce = {0.5020, 0.2902, 0.0824};
    Point p1 = {pG.x + (pD.x-pG.x)/3, pG.y +10};
    Point p2 = {pG.x + (pD.x-pG.x)*2/3, pG.y +10};
    bezier(s, pG, p1, p2, pD, brun_fonce);
}

void palmier(SURFACE *s, SURFACE *s2)
{
    Point centre = {620, 176};
    Couleur brun = {0.6431, 0.3686, 0.0980};

    //tronc
    Point p0 = {610, 176};
    Point p3 = {558, 846};
    Point p1 = {640, 400};
    Point p2 = {590, 622};
    bezier(s, p0, p1, p2, p3, brun);
    Point p = {650, p3.y};
    Point p4 = {p3.x + 31 , p3.y + 15};
    Point p5 = {p4.x + 31 , p3.y + 15};
    bezier(s, p3, p4, p5, p, brun);
    p = p0;
    p0.x += 20;
    p1.x += 30;
    p2.x += 40;
    p3.x = 650;
    bezier(s, p0, p1, p2, p3, brun);
    tracer_ligne(s, p, p0, brun);

    p = centre;
    p.y += 1;
    remplissage(s, s2, p, brun);

    //arcs du tronc
    p0.x = 572; p0.y = 750;
    p1.x = 645; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 584; p0.y = 675;
    p1.x = 645; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 595; p0.y = 600;
    p1.x = 646; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 605; p0.y = 525;
    p1.x = 648; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 613; p0.y = 450;
    p1.x = 649; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 618; p0.y = 375;
    p1.x = 649; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 619; p0.y = 300;
    p1.x = 645; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);
    p0.x = 615; p0.y = 225;
    p1.x = 638; p1.y = p0.y;
    arc_tronc_palmier(s, s2, p0, p1);

    //noix de coco
    Couleur coco = {0.4863, 0.2510, 0.0157};
    Couleur contour_coco = {0.2392, 0.1255, 0.0118};
    int rayon = 20;
    p0.x = centre.x + rayon;
    p0.y = centre.y;
    p1.x = centre.x - rayon + 3;
    p1.y = centre.y + rayon;
    cercle(s2, rayon, p0, coco);
    remplissage(s, s2, p0, coco);
    cercle(s, rayon, p0, contour_coco);
    cercle(s2, rayon, p1, coco);
    remplissage(s, s2, p1, coco);
    cercle(s, rayon, p1, contour_coco);

    //feuilles de palmier
    Couleur vert = {0.1137, 0.7020, 0.1137};

    //Feuille 1
    p3.x = 400;
    p3.y = 202;
    p1.x = 490;
    p1.y = 50;
    p2.x = 400;
    p2.y = 100;
    bezier(s, centre, p1, p2, p3, vert);
    p3.x = 400;
    p3.y = 202;
    p1.x = 500;
    p1.y = 150;
    p2.x = 421;
    p2.y = 175;
    bezier(s, centre, p1, p2, p3, vert);
    p.x = 600;
    p.y = 165;
    remplissage(s, s2, p, vert);

    //Feuille 2
    p3.x = 486;
    p3.y = 300;
    p1.x = 400;
    p1.y = 70;
    p2.x = 450;
    p2.y = 300;
    bezier(s, centre, p1, p2, p3, vert);
    p3.x = 486;
    p3.y = 300;
    p1.x = 570;
    p1.y = 240;
    p2.x = 497;
    p2.y = centre.y;
    bezier(s, centre, p1, p2, p3, vert);
    p.x = 600;
    p.y = 180;
    remplissage(s, s2, p, vert);

    //Feuille 3
    p3.x = 576;
    p3.y = 50;
    p1.x = 530;
    p1.y = 130;
    p2.x = 525;
    p2.y = 100;
    bezier(s, centre, p1, p2, p3, vert);
    p = p3;
    p3.x = 670;
    p3.y = 50;
    p1.x = 670;
    p1.y = 200;
    p2.x = 680;
    p2.y = 125;
    bezier(s, centre, p1, p2, p3, vert);
    p1.x = 580;
    p1.y = p.y - 10;
    p2.x = 625;
    p2.y = p.y - 10;
    bezier(s, p, p1, p2, p3, vert);
    p.x = 618;
    p.y = 96;
    remplissage(s, s2, p, vert);

    //Feuille 4
    p3.x = s->width - 1;
    p3.y = 96;
    p1.x = 640;
    p1.y = 200;
    p2.x = 660;
    p2.y = 70;
    bezier(s, centre, p1, p2, p3, vert);
    p = p3;
    p3.x = s->width - 1;
    p3.y = 241;
    p1.x = 640;
    p1.y = 200;
    p2.x = 660;
    p2.y = centre.y;
    bezier(s, centre, p1, p2, p3, vert);
    tracer_ligne(s, p, p3, vert);
    p.x = 660;
    p.y = 185;
    remplissage(s, s2, p, vert);
}

void ukulele(SURFACE *s,SURFACE *s2, Point p1, Point p3,Couleur manche,Couleur tete,Couleur caisse)
{
    int d=p1.y-p3.y;
    Couleur blanc={1,1,1};

    Point p2,p4,p5,p6,p7,p8,p9,p10,p11,p19,p20;

    //manche
    p2.x=p1.x-(int)(d/3);
    p2.y=p1.y;
    p4.x=p2.x;
    p4.y=p3.y;

    rectangle(s,p2,p4,p3,p1,manche);
    p11.x=p4.x+ (p3.x-p4.x)/2;
    p11.y=p4.y+ (p2.y-p4.y)/2;
    remplissage(s,s2,p11,manche);

    int intervalle=0;

    do
    {
        p19.x=p4.x;
        p19.y=p4.y+intervalle;
        p20.x=p3.x;
        p20.y=p3.y+intervalle;
        tracer_ligne(s,p19,p20,caisse);
        intervalle=intervalle+d/8;

    }while(intervalle<d);

    //tete
    p5.x=p4.x-d/8;
    p5.y=p4.y-d/8;
    p6.x=p3.x+d/8;
    p6.y=p5.y;
    p7.x=p5.x;
    p7.y=p5.y-d/3.5;
    p8.x=p6.x;
    p8.y=p7.y;
    p9.x=p7.x+ (p8.x-p7.x)/2;
    p9.y=p7.y-d/15;

    tracer_ligne(s,p7,p5,tete);
    tracer_ligne(s,p8,p6,tete);
    bezier(s,p7,p7,p9,p9,tete);
    bezier(s,p9,p9,p8,p8,tete);
    bezier(s,p5,p5,p4,p4,tete);
    bezier(s,p6,p6,p3,p3,tete);
    tracer_ligne(s,p4,p3,tete);

    tracer_ligne(s2,p7,p5,tete);
    tracer_ligne(s2,p8,p6,tete);
    bezier(s2,p7,p7,p9,p9,tete);
    bezier(s2,p9,p9,p8,p8,tete);
    bezier(s2,p5,p5,p4,p4,tete);
    bezier(s2,p6,p6,p3,p3,tete);
    tracer_ligne(s2,p4,p3,tete);

    p11.x=p9.x;
    p11.y=p6.y;
    remplissage(s,s2,p11,tete);

    tracer_ligne(s,p7,p5,manche);
    tracer_ligne(s,p8,p6,manche);
    bezier(s,p7,p7,p9,p9,manche);
    bezier(s,p9,p9,p8,p8,manche);
    bezier(s,p5,p5,p4,p4,manche);
    bezier(s,p6,p6,p3,p3,manche);
    tracer_ligne(s,p4,p3,manche);

    //caisse
    p10.x=p9.x;
    p10.y=p1.y+d+d/10;

    Point c1,c2,c3,c4,c5;
    c5.x=p9.x;
    c5.y=p2.y+d/2,
    c1.x=p7.x-d/5;
    c1.y=p2.y+(c5.y-p2.y)/2-d/15;
    c2.x=c1.x-d/20;
    c2.y=p10.y-d/9;
    c3.x=p8.x+d/5;
    c3.y=c1.y;
    c4.x=c3.x+d/20;
    c4.y=c2.y;

    Point c6,c7,c8,c9,c10,c11;
    c6.x=c1.x+d/12;
    c6.y=c1.y+d/8;
    c7.x=c3.x-d/12;
    c7.y=c6.y;

    c8.x=c2.x+d/12;
    c8.y=c2.y+d/8;
    c9.x=c4.x-d/12;
    c9.y=c8.y;

    Point p12;
    p11.x=p2.x;
    p11.y=c5.y;
    p12.x=p1.x;
    p12.y=c5.y;

    bezier(s,p2,c1,c6,p11,caisse);
    bezier(s,p11,c2,c8,p10,caisse);
    bezier(s,p1,c3,c7,p12,caisse);
    bezier(s,p12,c4,c9,p10,caisse);
    tracer_ligne(s,p2,p1,caisse);

    bezier(s2,p2,c1,c6,p11,caisse);
    bezier(s2,p11,c2,c8,p10,caisse);
    bezier(s2,p1,c3,c7,p12,caisse);
    bezier(s2,p12,c4,c9,p10,caisse);
    tracer_ligne(s2,p2,p1,caisse);

    remplissage(s,s2,c5,caisse);

    bezier(s,p2,c1,c6,p11,manche);
    bezier(s,p11,c2,c8,p10,manche);
    bezier(s,p1,c3,c7,p12,manche);
    bezier(s,p12,c4,c9,p10,manche);
    tracer_ligne(s,p2,p1,manche);

    c11.x=c5.x;
    c11.y=c6.y;
    int r1=d/10;
    cercle(s,r1,c11,manche);
    remplissage(s,s2,c11,manche);

    Point p21;
    p21.x=p7.x+d/12;
    p21.y=p7.y+d/12;
    r1=d/17;
    cercle(s,r1,p21,manche);
    remplissage(s,s2,p21,manche);

    p21.x=p5.x+d/12;
    p21.y=p5.y;
     r1=d/17;
    cercle(s,r1,p21,manche);
    remplissage(s,s2,p21,manche);

    p21.x=p8.x-d/12;
    p21.y=p8.y+d/12;
    r1=d/17;
    cercle(s,r1,p21,manche);
    remplissage(s,s2,p21,manche);

    p21.x=p6.x-d/12;
    p21.y=p6.y;
    r1=d/17;
    cercle(s,r1,p21,manche);
    remplissage(s,s2,p21,manche);
}

void glaciere(SURFACE *s,SURFACE *s2, Point p1, Point p2,Couleur face1,Couleur face2,Couleur face3,Couleur contour)
{
    int d=p2.x-p1.x;

    Point p3,p4,p5,p6,p7;

    //face 1
    p3.x=p1.x;
    p3.y=p1.y-d/1.25;
    p4.x=p2.x;
    p4.y=p3.y;

    rectangle(s,p1,p3,p4,p2,face1);
    rectangle(s2,p1,p3,p4,p2,face1);
    Point p8;
    p8.x=p3.x+(p4.x-p3.x)/2;
    p8.y=p3.y+(p1.y-p3.y)/2;
    remplissage(s,s2,p8,face1);

    //face 2
    p5.x=p3.x+d/2.375;
    p5.y=p3.y-d/3.16;
    p6.x=p5.x+d;
    p6.y=p5.y;

    tracer_ligne(s,p3,p4,face2);
    tracer_ligne(s,p5,p6,face2);
    bezier(s,p3,p3,p5,p5,face2);
    bezier(s,p4,p4,p6,p6,face2);

    tracer_ligne(s2,p3,p4,face2);
    tracer_ligne(s2,p5,p6,face2);
    bezier(s2,p3,p3,p5,p5,face2);
    bezier(s2,p4,p4,p6,p6,face2);

    //face 3
    p7.x=p6.x;
    p7.y=p2.y-d/3.16;

    tracer_ligne(s,p4,p2,face3);
    tracer_ligne(s,p6,p7,face3);
    bezier(s,p4,p4,p6,p6,face3);
    bezier(s,p2,p2,p7,p7,face3);

    tracer_ligne(s2,p4,p2,face3);
    tracer_ligne(s2,p6,p7,face3);
    bezier(s2,p4,p4,p6,p6,face3);
    bezier(s2,p2,p2,p7,p7,face3);

    p8.x=p4.x+(p6.x-p4.x)/2;
    p8.y=p4.y+(p2.y-p4.y)/2;
    remplissage(s,s2,p8,face3);

    //on remplit la face 2 en dernière
    bezier(s,p4,p4,p6,p6,face2);
    bezier(s2,p4,p4,p6,p6,face2);
    p8.x=p5.x+(p6.x-p5.x)/3;
    p8.y=p3.y-(p3.y-p5.y)/3;
    remplissage(s,s2,p8,face2);

    //les barres de la glaciere
    Point p9,p10,p11,p12,p13,p14,p15,p16;
    p9.x=p3.x;
    p9.y=p3.y+d/9;
    p10.x=p3.x;
    p10.y=p3.y+(p1.y-p3.y)/2;
    p11.x=p3.x;
    p11.y=p10.y+d/9;
    p12.x=p4.x;
    p12.y=p9.y;
    p13.x=p4.x;
    p13.y=p10.y;
    p14.x=p4.x;
    p14.y=p11.y;
    p15.x=p6.x;
    p15.y=p6.y+d/9;
    p16.x=p6.x;
    p16.y=p15.y+d/9;

    rectangle(s,p9,p3,p4,p12,contour);
    rectangle(s,p11,p10,p13,p14,contour);
    rectangle_diagonal(s,p14,p13,p15,p16,contour);
    rectangle_diagonal(s,p12,p4,p6,p15,contour);

    rectangle(s2,p9,p3,p4,p12,contour);
    rectangle(s2,p11,p10,p13,p14,contour);
    rectangle_diagonal(s2,p14,p13,p15,p16,contour);
    rectangle_diagonal(s2,p12,p4,p6,p15,contour);

    p8.x=p3.x+(p4.x-p3.x)/2;
    p8.y=p3.y+(p9.y-p4.y)/2;
    remplissage(s,s2,p8,contour);

    p8.x=p10.x+(p13.x-p10.x)/2;
    p8.y=p10.y+(p11.y-p13.y)/2;
    remplissage(s,s2,p8,contour);

    p8.x=p4.x+(p6.x-p4.x)/2;
    p8.y=p6.y+(p12.y-p6.y)/2;
    remplissage(s,s2,p8,contour);

    p8.x=p13.x+(p15.x-p13.x)/2;
    p8.y=p15.y+(p14.y-p15.y)/2;
    remplissage(s,s2,p8,contour);
}

void planche_surf(SURFACE *s, SURFACE *s2, Point pos, Couleur ci, Couleur ce)
{
    //pour la transition avec le sable
    Couleur sable_fonce = {0.8039, 0.7765, 0.3922};
    Point p0 = {pos.x - 45, pos.y + 1};
    Point p1 = {pos.x + 45, pos.y + 1};
    tracer_ligne(s, p0, p1, sable_fonce);

    //planche
    p0.x = pos.x - 35;
    p0.y = pos.y;
    p1.x = pos.x + 35;
    p1.y = pos.y;
    tracer_ligne(s, p0, p1, ce);
    Point top = {pos.x, pos.y - 400};
    //courbe gauche de la planche
    Point p2 = {p0.x - 25, p0.y - 125};
    Point p3 = {p0.x - 45, p0.y - 250};
    bezier(s2, p0, p2, p3, top, ce);
    //courbe droite de la planche
    Point p4 = {p1.x + 25, p1.y - 125};
    Point p5 = {p1.x + 45, p1.y - 250};
    bezier(s2, p1, p4, p5, top, ce);

    top.x -= 10;
    top.y += 50;
    remplissage(s, s2, top, ce);

    //Pour la couleur interieure de la planche a gauche
    p0.x += 10;
    p0.y += 2;
    Point p0bis = {pos.x - 10, pos.y + 2};
    bezier(s2, p0, p0, p0bis, p0bis, ci);
    p2.x += 10;
    p3.x += 10;
    bezier(s2, p0, p2, p3, top, ci);
    //Pour la couleur interieure de la planche a droite
    top.x = pos.x + 10;
    top.y = pos.y - 350;
    p1.x -= 10;
    p1.y += 2;
    Point p1bis = {pos.x + 10, pos.y + 2};
    bezier(s2, p1, p1, p1bis, p1bis, ci);
    for(int y = top.y; y<=p1bis.y; y++)
    {
        color(s2, p0bis.x, y, ci);
        color(s2, p1bis.x, y, ci);
    }
    p4.x -= 10;
    p5.x -= 10;
    bezier(s2, p1, p4, p5, top, ci);

    //remplissage des parties interieures
    p0.x += 3;
    p0.y -= 3;
    p1.x -= 3;
    p1.y -= 3;
    remplissage(s, s2, p0, ci);
    remplissage(s, s2, p1, ci);
}

// Application (test)
int main()
{
    // cree une surface
    SURFACE surf, surf2, surf3;
    // creation d'une image originale

    surface(&surf, 707, 1000);
    assert(surf.data != NULL); // controle sanitaire
    fill(&surf, 0,0,0);

    //2eme surface a remplir
    surface(&surf2, 707, 1000);
    assert(surf2.data != NULL); // controle sanitaire
    fill(&surf2, 0,0,0);

    //2eme surface a remplir
    surface(&surf3, 707, 1000);
    assert(surf3.data != NULL); // controle sanitaire
    fill(&surf3, 0,0,0);

    // Ensemble des couleurs utilisees dans le main
    Couleur rouge={1,0,0};
    Couleur bleu={0,0,1};
    Couleur blanc={1,1,1};
    Couleur aubergine={0.21,0,0.15};
    Couleur soleil={0.9804,0.9176,0.451};
    Couleur bleu_clair={0.078,0.5568,0.6078};
    Couleur bleu_turquoise={0.18,0.77,0.85};
    Couleur orange_rouge={0.866,0.3686,0.2901};
    Couleur bleu_mer = {0.3490, 0.4039, 0.6745};
    Couleur bleu_mer2 = {0.1373,0.5882,0.65098};
    Couleur bleu_mer3 = {0.160784,0.38823,0.6};
    Couleur marron = {0.3843,02745,0.2078};
    Couleur marron_clair ={0.8196,0.6588,0.533};
    Couleur voile_marron = {0.6862,0.5372,0.5137};
    Couleur coque = {0.12745,0.17059,0.2686};
    Couleur voile={0.8666,0.84314,0.7569};
    Couleur turquoise={0.4902,0.8,0.8431};
    Couleur couleur_surf = {0.7882, 0.3098, 0.3098};
    //Couleurs couché soleil
    Couleur bleu2={0.5686,0.7019,0.8443};
    Couleur orange_clair={0.9804,0.8431,0.7529};
    Couleur rose_clair={0.9608,0.7059,0.6863};
    //Couleurs glaciere
    Couleur face1={0.9451,0.90196,0.81569};
    Couleur face2={0.933,0.6431,0.65098};
    Couleur face3={0.9529,0.8,0.7137};
    Couleur contour={0.5411,0.4627,0.6235};

    //ciel degrade
    coucher_soleil(&surf, bleu2, orange_clair, rose_clair);

    //soleil
    int rayon=100;
    dessine_soleil(&surf, &surf2,rayon, soleil);

    //sable
    sable(&surf, &surf2);

    //mer
    Point p6={0,561}, p7={706,740};
    mer(&surf, &surf2, p6, p7, 321, bleu_mer2, blanc, turquoise);

    //poissons
    poissons(&surf, &surf2);

    //nuages
    ciel_nuages(&surf, &surf2);

    //bateaux
    //p8 et p9 pour positionner le bateau selon les 2 extremités (defini aussi la taille)
    Point p8={195,428}, p9={300,428};
    bateau(&surf,&surf2,p8,p9,bleu_mer3,blanc,aubergine, bleu_clair);

    p8.x=639;
    p8.y=325;
    p9.x=686;
    p9.y=325;
    bateau(&surf,&surf2,p8,p9,coque,voile,aubergine, bleu_clair);

    //ballon
    Point p1 = {100, 700};
    int rayon_ballon = 30;
    ballon(&surf, &surf2, p1, rayon_ballon);
    p1.x = 332;
    p1.y = 917;
    rayon_ballon = 50;
    ballon(&surf, &surf2, p1, rayon_ballon);

    //serviettes
    p1.x = 155;
    p1.y = 700;
    serviette(&surf, &surf2, p1, bleu2);

    //oiseaux
    p1.x = 350;
    p1.y = 40;
    int hauteur_oiseau = 25;
    oiseau(&surf, &surf2, p1, hauteur_oiseau);
    p1.x = 390;
    p1.y = 53;
    hauteur_oiseau = 10;
    oiseau(&surf, &surf2, p1, hauteur_oiseau);
    p1.x = 335;
    p1.y = 66;
    hauteur_oiseau = 20;
    oiseau(&surf, &surf2, p1, hauteur_oiseau);

    //palmier
    palmier(&surf, &surf2);

    //glaciere
    p1.x=214;
    p1.y=800;
    Point p2;
    p2.x=289;
    p2.y=800;
    glaciere(&surf,&surf2,p1,p2,face1,face2,face3,contour);

    //ukulele
    p1.x=279;
    p1.y=709;
    p2.x=279;
    p2.y=765;
    ukulele(&surf,&surf2,p2,p1,marron,marron_clair,marron_clair);

    //planche de surf
    p1.x = 460;
    p1.y = 950;
    planche_surf(&surf, &surf2, p1, blanc, couleur_surf);

    //mettre un filtre par dessus notre plage pour adoucir les contour des objets
    //si on souhaite l'utiliser, il faut afficher la surf3 au lieu de la surf car le filtre se trouve sur la surf3
    filtre(&surf,&surf3);

    printf("\nThe beach picture was generated.\n");

    // test: ecriture d'image
    FILE *output = fopen("Beach.ppm", "w");
    if (output == NULL)
    {
        printf("Erreur d'ouverture du fichier de sortie\n");
        return 1;
    } // controle sanitaire

    // controle sanitaire
    ppm_write(&surf, output);
    fclose(output);
    // nettoyage
    _surface(&surf);
    // that's all folks!
    return 0;
}
