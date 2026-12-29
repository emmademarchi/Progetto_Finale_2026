/*
Emma De Marchi 2137423
*/

#include "Viewer.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

Viewer::Viewer(int width, int height) : ptrWindow_(nullptr), zoom_(1), angleX_(0), angleY_(0)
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
    glEnable(GL_DEPTH_TEST);
}

void Viewer::run(const SurfaceMesh& mesh, const Domain& d, const std::vector<double>& path)
{
    while(!glfwWindowShouldClose(ptrWindow_))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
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
}

void Viewer::setupCamera() const
{

}

void Viewer::drawSurface(const SurfaceMesh& mesh, const Domain& d) const
{

}

void Viewer::drawPath(const SurfaceMesh& mesh, const Domain& d, const std::vector<double>& path) const
{

}   
