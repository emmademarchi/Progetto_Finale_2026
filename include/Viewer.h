/*
Emma De Marchi 2137423
da commentare bene prima di inviare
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
        void run(const SurfaceMesh& mesh, const Domain& d, const std::vector<double>& traiettoria);
        //la traiettoria devo controllare che tipo usa nicolo per il vettore
        //copia e assegnamento  disabilitate
        Viewer(const Viewer& view) = delete;
        Viewer& operator=(const Viewer& view) = delete;
        ~Viewer();
    private:
    //gestione dei tasti
    void handleInput();
    //impostazione della camera
    void setupCamera() const ;
    //disegno della superficie
    void drawSurface(const SurfaceMesh& mesh, const Domain& d) const ;
    //disegno della traiettoria
    void drawPath(const SurfaceMesh& mesh, const Domain& d, const std::vector<double>& traiettoria) const ;

    //dati membro
    GLFWwindow* ptrWindow_;
    float angolo1_;
    float angolo2_;
};

#endif
