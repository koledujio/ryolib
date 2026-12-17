#pragma once

#include <atomic>

namespace ryo {
    class ObjectControl;

    class Object {
    public:
        ObjectControl* getControl() const;

        Object(const Object&) = delete;
        Object& operator=(const Object&) = delete;

    protected:
        Object();
        virtual ~Object() = default;

    private:
        static void performSuicide(Object* thisObject);

        ObjectControl* m_control;
    };

    class ObjectControl final {
    public:
        explicit ObjectControl(Object* object, void (*destroyCallback)(Object*));

        Object* getObject() const;

        bool retain();
        void retainWeak();

        bool release();
        bool releaseWeak();

    private:
        std::atomic<unsigned int> m_strongRefCount = 1;
        std::atomic<unsigned int> m_weakRefCount = 1;

        std::atomic<Object*> m_object;
        void (*m_suicideCallback)(Object*);
    };
};