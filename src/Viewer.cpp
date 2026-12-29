/*
Emma De Marchi 2137423
*/

#include "Viewer.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

Viewer::Viewer(int width, int height) : ptrWindow_(nullptr), zoom_(1), angoloX_(0), angoloY_(0)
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

    //rendere attivo il contesto rendendolo corrente e attivare il test di profondità da finire
}

void Viewer::run(const SurfaceMesh& mesh, const Domain& d, const std::vector<double>& path)
{

}

Viewer::~Viewer()
{

}

void Viewer::handleInput()
{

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
