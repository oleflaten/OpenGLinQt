#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSurfaceFormat>
#include <QDebug>

#include "renderer.h"
#include "logger.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent), ui(new Ui::MainWindow)
{
    //this sets up what's in the mainwindow.ui - the GUI
    ui->setupUi(this);
    init(); //initializes parts of the program
}

MainWindow::~MainWindow()
{
    delete mRenderer;
    delete ui;
}

void MainWindow::init()
{
    //This will contain the setup of the OpenGL surface we will render into
    QSurfaceFormat format;

    //OpenGL v 4.1 - (Ole Flaten's Mac does not support higher than this - sorry!)
    //you can try other versions, but then have to update Renderer and Shader
    //to inherit from other than QOpenGLFunctions_4_1_Core
    //(The 3DProgramming course does not use anything from higher than 4.1, so please don't change it)
    format.setVersion(4, 1);
    //Using the main profile for OpenGL - no legacy code permitted
    format.setProfile(QSurfaceFormat::CoreProfile);
    //A QSurface can be other types than OpenGL
    format.setRenderableType(QSurfaceFormat::OpenGL);

    //This should activate OpenGL debug Context used in Renderer::startOpenGLDebugger().
    //This line (and the startOpenGLDebugger() and checkForGLerrors() in Renderer class)
    //can be deleted, but it is nice to have some OpenGL debug info!
    format.setOption(QSurfaceFormat::DebugContext);

    // The surface will need a depth buffer - (not requiered to set in glfw-tutorials)
    format.setDepthBufferSize(24);

    //Just prints out what OpenGL format we try to get
    // - this can be deleted
    qDebug() << "Requesting surface format: " << format;

    //We have a surface format for the OpenGL window, so let's make it:
    mRenderer = new Renderer(format, this);

    //Check if Renderer did initialize, else prints error and quit
    if (!mRenderer->context()) {
        qDebug() << "Failed to create context. Can not continue. Quits application!";
        delete mRenderer;
        return;
    }

    //The OpenGL Renderer got made, so continuing the setup:
    //We put the Renderer inside a QWidget so we can put in into a
    //layout that is made in the .ui-file
    // (Qt has a QOpenGLWidget but that forces us to use more Qt specific OpenGL-stuff
    //  So we make a Renderer manually to get more freedom)
    mRendererContainer = QWidget::createWindowContainer(mRenderer);
    //OpenGLLayout is made in the mainwindow.ui-file!
    ui->OpenGLLayout->addWidget(mRendererContainer);

    //sets the keyboard input focus to the Renderer when program starts
    // - can be deleted, but then you have to click inside the Renderer to get the focus
    mRendererContainer->setFocus();

    //feed in MainWindow to the logger - has to be done, else logger will crash program
    Logger::getInstance().setMainWindow(this);;
}

//Example of a slot called from the button on the top of the program.
void MainWindow::on_rotationButton_toggled(bool checked)
{
    if(checked)
    {
        mRenderer->mRotate = true;
        ui->rotationButton->setText("Stop rotation");
    }
    else
    {
        mRenderer->mRotate = false;
        ui->rotationButton->setText("Start rotation");
    }
}

//File menu Exit closes the program
void MainWindow::on_fileExit_triggered()
{
    close();       //Shuts down the whole program
}

