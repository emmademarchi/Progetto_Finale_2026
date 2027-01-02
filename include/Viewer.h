/*
Emma De Marchi 2137423
*/

#ifndef VIEWER_H
#define VIEWER_H

#include "SurfaceMesh.h"
#include "Types.h"
#include <vector>
//l'include per glfw va nel cpp

struct GLFWwindow;

class Viewer
{
    public:
        Viewer(int width, int height);
        //funzione run
        void run(const SurfaceMesh& mesh, const Domain& d, const std::vector<Point>& path);
        //la traiettoria devo controllare che tipo usa nicolo per il vettore
        //copia e assegnamento  disabilitate
        Viewer(const Viewer& view) = delete;
        Viewer& operator=(const Viewer& view) = delete;
        ~Viewer();
    private:
        //gestione dei tasti???
        void handleInput();
        //impostazione della camera
        void setupCamera() const ;
        //disegno della superficie
        void drawSurface(const SurfaceMesh& mesh, const Domain& d) const ;
        //disegno della traiettoria
        void drawPath(const SurfaceMesh& mesh, const Domain& d, const std::vector<Point>& path) const ;
        //disegno gli assi
        void drawAxes() const;
        //funzione per riscalare
        void pathVertex(const Point& p, const Domain& d, double zMin, double range) const ;


    //puntatore alla finestra: che tipo è???
    GLFWwindow* ptrWindow_;
    float zoom_;
    float angleX_;
    float angleY_;
    float panX_;
    float panY_;

};

#endif
