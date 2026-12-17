#pragma once

#include "../../demo.h"

#include <cstdio>
#include <utility>

#include <ryolib/runtime/runtime.h>

class TestObject : public ryo::Object {
public:
    explicit TestObject(int id) : m_id(id) {
        printf("[Object %d] Constructed\n", m_id);
    }

    ~TestObject() override {
        printf("[Object %d] Destroyed\n", m_id);
    }

    void hello() const {
        printf("[Object %d] Hello!\n", m_id);
    }

private:
    int m_id;
};

class DerivedTestObject : public TestObject {
public:
    explicit DerivedTestObject(int id) : TestObject(id), m_id(id) {
        printf("[Derived object %d] Constructed\n", m_id);
    }

    ~DerivedTestObject() override {
        printf("[Derived object %d] Destroyed\n", m_id);
    }
private:
    int m_id;
};

class ObjectDemo : public Demo {
public:
    const char* titleGet() const override {
        return "Object Lifetime";
    }

    bool init(DemoContext& ctx) override {
        printf("\nObject lifetime test...\n");

        printf("\n1. Creating an object (expected output: \"[Object 1] Constructed\" & \"[Object 1] Hello\"...\n\n");

        ryo::Ref<TestObject> first = ryo::Make<TestObject>(1);

        if (!first) {
            printf("Object or reference creation failed!\n");
            return true;
        }

        first->hello();
        printf("\nObject and reference creation succeeded!\n");

        printf("\n2. Strong reference copying... ");

        ryo::Ref<TestObject> second = first;

        if (!first) {
            printf("\n\nOriginal object reference invalid!\n");
            return true;
        }

        if (!second) {
            printf("\n\nCopied object reference invalid!\n");
            return true;
        }

        printf("success!\n");

        printf("\n3. Creation of weak reference to object... ");

        ryo::Weak<TestObject> weak = first;

        if (weak.expired()) {
            printf("\n\nWeak reference expired!\n");
            return true;
        }

        printf("success!\n");

        printf("\n4. Testing weak reference locking (expected output: \"[Object 1] Hello\")...\n\n");

        {
            ryo::Ref<TestObject> locked = weak.lock();

            if (locked) {
                locked->hello();
                printf("\nWeak reference valid!\n");
            } else {
                printf("\nInvalid weak reference!\n");
                return true;
            }
        }

        printf("\n5. Releasing strong references (expected output \"[Object 1] Destroyed\")...\n\n");

        first.reset();

        if (weak.expired()) {
            printf("\nObject destroyed too early!\n");
            return true;
        }

        second.reset();

        if (!weak.expired()) {
            printf("Object not destructed despite no strong references!\n");
            return true;
        }

        printf("\nObject destructed after strong references have been destroyed successfully!\n");

        printf("\n6. Testing weak reference locking after object destruction... ");

        ryo::Ref<TestObject> expiredLock = weak.lock();
        if (expiredLock) {
            printf("\n\nObject reference not null after locking expired weak reference!\n");
            return true;
        }

        printf("success!\n");

        printf("\n7. Releasing weak reference... ");

        weak.reset();

        printf("done!\n");

        printf("\n8. Testing move semantics (expected output: \"[Object 2] Constructed\" & \"[Object 2] Destroyed\")...\n\n");

        ryo::Ref<TestObject> original = ryo::Make<TestObject>(2);
        ryo::Weak<TestObject> originalWeak = original;

        ryo::Ref<TestObject> moved = std::move(original);
        if (original) {
            printf("\nOriginal reference, which has been moved is valid despite moving!\n");
            return true;
        }
        if (!moved) {
            printf("\nMoved reference is invalid!\n");
            return true;
        }

        moved.reset();

        if (!originalWeak.expired()) {
            printf("\nOriginal weak reference not expired after destroying moved object reference!\n");
            return true;
        }

        originalWeak.reset();

        printf("\nMove semantics work as expected!\n");

        printf("\n9. Testing inheritance conversions (expected output: \"[Object 3] Constructed\", \"[Derived object 3] Constructed]\", \"[Derived object 3] Destroyed\", \"[Object 3] Destroyed\") ...\n\n");

        ryo::Ref<DerivedTestObject> derived = ryo::Make<DerivedTestObject>(3);

        ryo::Ref<TestObject> base = derived;
        ryo::Weak<TestObject> baseWeak = derived;

        if (!base) {
            printf("\nCopied base class reference of derived class reference invalid!\n");
            return true;
        }
        if (baseWeak.expired()) {
            printf("\nBase class weak reference of derived class object reference expired!\n");
            return true;
        }

        derived.reset();
        base.reset();

        if (!baseWeak.expired()) {
            printf("Base class weak reference of derived class object reference not expired after releasing all strong references\n");
            return true;
        }

        baseWeak.reset();

        printf("\nInheritance conversions work as expected!\n");

        printf("\nTest completed successfully (i hope :3)!\n");
        return true;
    }

    void quit(DemoContext& ctx) override {}

    void update(DemoContext& ctx, float dt) override {}

    void render(DemoContext& ctx) override {}
};