/****************************************************************************
** Generated QML type registration code
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <QtQml/qqml.h>
#include <QtQml/qqmlmoduleregistration.h>

#if __has_include(<controllerhandlerstatus.h>)
#  include <controllerhandlerstatus.h>
#endif
#if __has_include(<cursornavigationshortcuts.h>)
#  include <cursornavigationshortcuts.h>
#endif


#if !defined(QT_STATIC)
#define Q_QMLTYPE_EXPORT Q_DECL_EXPORT
#else
#define Q_QMLTYPE_EXPORT
#endif
Q_QMLTYPE_EXPORT void qml_register_types_org_kde_bigscreen_controllerhandler()
{
    qmlRegisterModule("org.kde.bigscreen.controllerhandler", 254, 0);
    QT_WARNING_PUSH QT_WARNING_DISABLE_DEPRECATED
    qmlRegisterTypesAndRevisions<ControllerHandlerStatus>("org.kde.bigscreen.controllerhandler", 254);
    qmlRegisterTypesAndRevisions<CursorNavigationShortcuts>("org.kde.bigscreen.controllerhandler", 254);
    QT_WARNING_POP
    qmlRegisterModule("org.kde.bigscreen.controllerhandler", 254, 254);
}

static const QQmlModuleRegistration orgkdebigscreencontrollerhandlerRegistration("org.kde.bigscreen.controllerhandler", qml_register_types_org_kde_bigscreen_controllerhandler);
