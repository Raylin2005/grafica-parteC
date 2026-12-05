
#include <GL/glut.h>

// PARTE C

float rotacion = 0.0;

/* Configuración de iluminación reutilizada de la Parte B */
void initLuz()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    GLfloat posLuz[] = {4.0, 6.0, 5.0, 1.0};
    GLfloat difusa[] = {0.9, 0.9, 0.9, 1.0};
    GLfloat ambiente[] = {0.2, 0.2, 0.2, 1.0};
    GLfloat especular[] = {1.0, 1.0, 1.0, 1.0};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat brillo[] = {50.0};

    glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
    glMaterialfv(GL_FRONT, GL_SHININESS, brillo);
}

/* Dibujar las cuatro caras triangulares de la pirámide */
void dibujarPiramide()
{
    glBegin(GL_TRIANGLES);

    /* Cara frontal */
    glNormal3f(0.0, 0.4472, 0.8944);
    glColor3f(1.0, 0.2, 0.2);

    glVertex3f(0, 1, 0);
    glVertex3f(-1, -1, 1);
    glVertex3f(1, -1, 1);

    /* Cara derecha */
    glNormal3f(0.8944, 0.4472, 0.0);
    glColor3f(0.2, 1.0, 0.2);

    glVertex3f(0, 1, 0);
    glVertex3f(1, -1, 1);
    glVertex3f(1, -1, -1);

    /* Cara trasera */
    glNormal3f(0.0, 0.4472, -0.8944);
    glColor3f(0.2, 0.2, 1.0);

    glVertex3f(0, 1, 0);
    glVertex3f(1, -1, -1);
    glVertex3f(-1, -1, -1);

    /* Cara izquierda */
    glNormal3f(-0.8944, 0.4472, 0.0);
    glColor3f(1.0, 1.0, 0.2);

    glVertex3f(0, 1, 0);
    glVertex3f(-1, -1, -1);
    glVertex3f(-1, -1, 1);

    glEnd();
}

/**
¿Cómo se eligió la normal de la cara frontal?

Se calcula un vector perpendicular a la superficie del triángulo.
Para la cara frontal se utiliza el vector (0, 0.4472, 0.8944).

Este vector apunta hacia afuera de la pirámide y está normalizado,
es decir, tiene una longitud aproximada de 1.

La normal permite que OpenGL calcule correctamente cómo incide
la luz sobre esa cara.
*/

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0, 2, 7,
              0, 0, 0,
              0, 1, 0);

    /* Aplicar la rotación a la pirámide */
    glRotatef(rotacion, 0.0, 1.0, 0.0);

    dibujarPiramide();

    glutSwapBuffers();
}

/* Actualizar el ángulo para producir una rotación lenta */
void actualizar(int valor)
{
    rotacion += 1.0;

    if (rotacion >= 360.0)
    {
        rotacion = 0.0;
    }

    glutPostRedisplay();

    glutTimerFunc(16, actualizar, 0);
}

/* Configurar la perspectiva de la cámara */
void reshape(int ancho, int alto)
{
    if (alto == 0)
        alto = 1;

    glViewport(0, 0, ancho, alto);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, (float)ancho / (float)alto, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

void init()
{
    glClearColor(0.1, 0.1, 0.1, 1.0);
    initLuz();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(700, 600);
    glutCreateWindow("Parte C - Piramide Iluminada");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    /* Iniciar el temporizador de rotación */
    glutTimerFunc(16, actualizar, 0);

    glutMainLoop();

    return 0;
}

