#pragma once

#include <string>
#include <memory>
#include <functional>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <utility>

namespace Rasiel {

class Instance;
class Behavior;

// ---------------------
// Behavior base class
// ----------------------
class Behavior {
public:
    virtual ~Behavior() = default;

    Instance* owner = nullptr;

    virtual void onCreate(Instance&) {}
    virtual void onChanged(const std::string&) {}
};

// --------------
// Scene Object
// --------------
class Instance {
public:
    std::string name;
    std::string className;

    Instance* parent = nullptr;

    std::unordered_map<std::string, std::shared_ptr<Instance>> children;
    std::unordered_map<std::string, std::shared_ptr<Behavior>> components;

    std::function<void(const std::string&)> onChanged;

    Instance(std::string cls, std::string n)
        : name(std::move(n)), className(std::move(cls)) {}

    template<typename T>
    std::shared_ptr<T> getComponent()
    {
        for (auto& [_, component] : components)
        {
            auto casted = std::dynamic_pointer_cast<T>(component);
            if (casted)
                return casted;
        }
        return nullptr;
    }

    void notify(const std::string& event)
    {
        std::cout << "notify: " << event << " on " << name << "\n";

        if (onChanged)
            onChanged(event);
    }
};

// --------------------
// Application root
// --------------------
class App {
public:
    std::shared_ptr<Instance> root;

    App()
    {
        root = std::make_shared<Instance>("App", "Root");
    }
};

// -------------------------
// Behavior factory registry
// -------------------------
class ClassRegistry {
public:
    using Creator = std::function<std::shared_ptr<Behavior>()>;

    static std::unordered_map<std::string, Creator>& registry()
    {
        static std::unordered_map<std::string, Creator> instance;
        return instance;
    }

    static void Register(const std::string& name, Creator creator)
    {
        registry()[name] = std::move(creator);
    }

    static std::shared_ptr<Behavior> Create(const std::string& name)
    {
        auto& reg = registry();
        auto it = reg.find(name);

        if (it == reg.end())
            return nullptr;

        return it->second();
    }
};

// ---------------------
// Scene utilities
// --------------------
class Explorer {
public:
    static std::shared_ptr<Instance> createObject(
        const std::string& className,
        const std::shared_ptr<Instance>& parent,
        const std::string& name)
    {
        auto object = std::make_shared<Instance>(className, name);
        object->parent = parent.get();

        parent->children[name] = object;

        auto behavior = ClassRegistry::Create(className);

        if (behavior)
        {
            behavior->owner = object.get();

            object->components[className] = behavior;

            object->onChanged = [behavior](const std::string& event)
            {
                behavior->onChanged(event);
            };

            behavior->onCreate(*object);
        }

        return object;
    }

    static void Clear(const std::shared_ptr<Instance>& instance)
    {
        if (!instance)
            return;

        for (auto& [_, child] : instance->children)
        {
            Clear(child);
            child->parent = nullptr;
        }

        instance->children.clear();
    }

    static std::shared_ptr<Instance> FindByPath(
        const App& app,
        const std::string& path)
    {
        std::shared_ptr<Instance> current = app.root;

        std::stringstream stream(path);
        std::string segment;

        while (std::getline(stream, segment, '/'))
        {
            auto it = current->children.find(segment);

            if (it == current->children.end())
                return nullptr;

            current = it->second;
        }

        return current;
    }
};

// -----------------------
// Debug utilities
// -----------------------
static size_t getSize(const std::shared_ptr<Instance>& node)
{
    if (!node)
        return 0;

    size_t size = sizeof(Instance);

    size += node->name.capacity();
    size += node->className.capacity();

    for (auto& [_, child] : node->children)
        size += getSize(child);

    return size;
}

static void debug(const std::shared_ptr<Instance>& node, int depth = 0)
{
    if (!node)
        return;

    for (int i = 0; i < depth; i++)
        std::cout << "  ";

    std::cout
        << node->name
        << " (" << node->className << ")"
        << " | children: " << node->children.size()
        << " | size: " << getSize(node)
        << " bytes\n";

    for (auto& [_, child] : node->children)
        debug(child, depth + 1);
}

}