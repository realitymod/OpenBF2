// [TEMP] [CHOSEN, not recovered] Test scaffolding for python::wrapObject on a destroyed object.
// Real Object, PythonComp and wrapObject bodies; the
// fixture attaches the cached wrapper itself and replays Object::destroy's component loop, because
// Object::destroy needs a live ObjectManager. No boot, map or client.
#include <cstdio>
#include <Python.h>
#define private public
#define protected public
#include "../BF2/Game/Objects/Object.h"
#include "../BF2/Game/Python/PythonComp.h"
#undef private
#undef protected
#include "../BF2/Core/Ids.h"

namespace dice { namespace hfe { namespace python {
PyObject* wrapObject(world::IObject*);
} } }

using namespace dice::hfe;

namespace {

int g_failures = 0;

void check(bool ok, const char* what)
{
    std::printf("%s: %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok)
        ++g_failures;
}

} // namespace

int main()
{
    Py_Initialize();
    PyObject* dict = PyDict_New();
    PyObject* name = PyString_FromString("Object");
    PyObject* objectClass = PyClass_New(0, dict, name);
    PyObject* wrapper = PyInstance_New(objectClass, 0, 0);
    check(wrapper && PyInstance_Check(wrapper), "fixture wrapper is an old-style instance, as production");

    world::Object* object = new world::Object(0);
    python::PythonComp* comp = new python::PythonComp(wrapper);   // takes the fixture's reference
    object->setComponent(IID_IPythonComp, comp);
    comp->release();                                              // as wrapObject: the object owns it

    PyObject* live = python::wrapObject(object);
    check(live == wrapper, "live object returns its cached wrapper");
    check(wrapper->ob_refcnt == 2, "cached return adds one owned reference");
    Py_DECREF(live);

    // Python keeps the wrapper alive past destruction, so the pre-fix fast path would return a live
    // instance here instead of crashing; the check below is about what the fix returns.
    Py_INCREF(wrapper);
    object->m_isObjectDestroyed = true;                           // Object::destroy's flag...
    for (world::Object::ComponentMap::iterator it = object->m_components.begin();
         it != object->m_components.end(); ++it)
        if (it->second.get())
            it->second->destroy();                                // ...and its component loop
    check(wrapper->ob_refcnt == 1, "PythonComp::destroy drops the cached wrapper's reference");
    check(object->queryComponent(IID_IPythonComp, IID_IPythonComp) != 0,
          "destroyed object keeps the component attached until it is deleted");

    PyObject* stale = python::wrapObject(object);
    check(stale == Py_None, "destroyed object wraps to None instead of the cached wrapper");
    check(wrapper->ob_refcnt == 1, "destroyed-object wrap does not touch the wrapper's refcount");
    Py_XDECREF(stale);

    Py_DECREF(wrapper);
    Py_DECREF(objectClass);
    Py_DECREF(name);
    Py_DECREF(dict);
    std::printf("%s\n", g_failures ? "FAILED" : "ALL PASSED");
    return g_failures ? 1 : 0;
}
