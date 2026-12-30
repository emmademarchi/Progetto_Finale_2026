/*
Emma De Marchi 2137423

questa è una versione provvisoria: se compilata viene fuori una finestra nera con un triangolo colorato
questa versione l'ho scritta solo per controllare la compilazione del progetto e delle funzioni che ho fatto fin ora
ho finito i messaggi gratuiti di claude quindi per oggi non vado più avanti
*/

#include "Viewer.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

Viewer::Viewer(int width, int height) : ptrWindow_(nullptr), zoom_(1), angleX_(-60), angleY_(30), panX_(0), panY_(0)
{
    if(!glfwInit())
    {
        throw std::runtime_error("inizializzazione di GLFW fallita");
    }

    ptrWindow_ = glfwCreateWindow(width, height, "Discesa del gradiente" , nullptr, nullptr);

    if(ptrWindow_ == nullptr)
    {
        glfwTerminate();
        throw std::runtime_error("creazione della finestra fallita");
    }

    //rendere attivo il contesto rendendolo corrente e attivare il test di profondità
    glfwMakeContextCurrent(ptrWindow_);
    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void Viewer::run(const SurfaceMesh& mesh, const Domain& d, const std::vector<Point>& path)
{
    while(!glfwWindowShouldClose(ptrWindow_))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        setupCamera();
        drawAxes();
        drawSurface(mesh, d); //apre il disegno
        drawPath(mesh, d, path);
        glfwSwapBuffers(ptrWindow_);
        glfwPollEvents();
        handleInput();

    }

}

Viewer::~Viewer()
{
    glfwDestroyWindow(ptrWindow_);
    glfwTerminate();
}

void Viewer::handleInput()
{
    if(glfwGetKey(ptrWindow_, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(ptrWindow_, GLFW_TRUE);
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        --angleY_;
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        ++angleY_;
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_UP) == GLFW_PRESS)
    {
        --angleX_;
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        ++angleX_;
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_W) == GLFW_PRESS)
    {
        zoom_ *= 1.02f; //avvicina
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_S) == GLFW_PRESS)
    {
        zoom_ *= 0.98f; //allontana
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_R) == GLFW_PRESS)
    {
        zoom_ = 1;
        angleX_ = -60;
        angleY_ = 30;
        panX_ = 0;
        panY_ = 0;
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_J) == GLFW_PRESS)
    {
        panX_ -= 0.03f;//sposta a sinistra
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_L) == GLFW_PRESS)
    {
        panX_ += 0.03f;//sposta a destra
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_K) == GLFW_PRESS)
    {
        panY_ -= 0.03f;//sposta in basso
    }

    if(glfwGetKey(ptrWindow_, GLFW_KEY_I) == GLFW_PRESS)
    {
        panY_ += 0.03f;//sposta in alto
    }
}

void Viewer::setupCamera() const
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-3.2, 3.2, -2.4, 2.4, -10, 10);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(panX_, panY_, 0.0);
    glRotatef(angleX_, 1, 0, 0);
    glRotatef(angleY_, 0, 0, 1);
    glScalef(zoom_, zoom_, zoom_);
}

void Viewer::drawSurface(const SurfaceMesh& mesh, const Domain& d) const
{   
    double range = mesh.getZMax() - mesh.getZMin();
    if(range == 0)
    {
        range = 1;
    }
    
    glBegin(GL_TRIANGLES);
    for(const Triangle& t : mesh.getTriangles())
    {
        for(std::size_t k : {t.a, t.b, t.c})
        {
            const Vertex& v = mesh.getVertices()[k];

            double nx = 2.0 * (v.x - d.xMin) / (d.xMax - d.xMin) - 1.0;
            double ny = 2.0 * (v.y - d.yMin) / (d.yMax - d.yMin) - 1.0;

            double h = (v.z - mesh.getZMin()) / range;
            
            float s = 0.7f + 0.3f * h;
            glColor3f(0.647f * s, 0.851f * s, 0.992f * s);
            glVertex3d(nx, ny, h - 0.5);
        }
    }
    glEnd();
}

void Viewer::drawPath(const SurfaceMesh& mesh, const Domain& d, const std::vector<Point>& path) const
{
    double range = mesh.getZMax() - mesh.getZMin();
    if(range == 0)
    {
        range = 1;
    }
    
    glLineWidth(3.0f);
    glColor3f(1,0,0);
    glBegin(GL_LINE_STRIP);

    for(const Point& p : path)
    {
        pathVertex(p, d, mesh.getZMin(), range);
    }

    glEnd();

    if(!path.empty())
    {
        glPointSize(10.0f);
        glBegin(GL_POINTS);
        glColor3f(0.0f, 0.7f, 0.0f); //verde
        pathVertex(path.front(), d, mesh.getZMin(), range); //punto iniziale
        glColor3f(0.6f, 0.0f, 0.8f); //viola
        pathVertex(path.back(), d, mesh.getZMin(), range); //punto finale
        glEnd();
    }
}

void Viewer::drawAxes() const
{
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3d(0,0,0);
    glVertex3d(-1.0, -1.0, -0.5);
    glVertex3d(100, -1.0, -0.5);
    glVertex3d(-1.0, -1.0, -0.5);
    glVertex3d(-1.0, 100, -0.5);
    glVertex3d(-1.0, -1.0, -0.5);
    glVertex3d(-1.0, -1.0, 100);
    glEnd();
}

void Viewer::pathVertex(const Point& p, const Domain& d, double zMin, double range) const
{
    double nx = 2.0 * (p.x - d.xMin) / (d.xMax - d.xMin) - 1.0;
    double ny = 2.0 * (p.y - d.yMin) / (d.yMax - d.yMin) - 1.0;
    double nz = (p.z - zMin) / range - 0.5 + 0.02;
    glVertex3d(nx, ny, nz);

}

//da controllare Point con gli altri perchè è un tipo provvisorio
