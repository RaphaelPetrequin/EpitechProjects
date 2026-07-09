/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** HittableFactory
*/

#include <dlfcn.h>
#include <filesystem>

#include "HittableFactory.hpp"
#include "HittableFactoryException.hpp"
// #include "MaterialFactory.hpp"

namespace raytracer
{

    static HittableFactory* global_factory = nullptr;

    HittableFactory::HittableFactory()
    {
        global_factory = this;
    }

    HittableFactory& HittableFactory::instance()
    {
        static HittableFactory factory;
        return factory;
    }

    void HittableFactory::registerHittable(const std::string& name, HittableConstructor ctor)
    {
        _hittableMap[name] = ctor;
    }

    void HittableFactory::registerMaterial(const std::string& name, MaterialConstructor ctor)
    {
        _materialMap[name] = ctor;
    }

    std::shared_ptr<IHittable> HittableFactory::fromMap(const std::unordered_map<std::string, std::string>& data, std::string name)
    {
        HittableFactory& factory = instance();
        std::string materialName = "";

        try {
            materialName = data.at("material");
        } catch(const std::out_of_range& e) {
            THROW_HITTABLEFACTORY_EXCEPTION("Material not found in data map");
        }

        auto materialIt = factory._materialMap.find(materialName);
        if (materialIt == factory._materialMap.end())
        {
            THROW_HITTABLEFACTORY_EXCEPTION("Material not found: " + materialName);
        }
        auto material = materialIt->second(data);

        auto it = factory._hittableMap.find(name);
        if (it == factory._hittableMap.end())
        {
            THROW_HITTABLEFACTORY_EXCEPTION("Hittable not found: " + name);
        }

        return it->second(data, material);
    }

    std::shared_ptr<IHittable> HittableFactory::fromMap(const std::unordered_map<std::string, std::string>& data, std::string name, std::shared_ptr<IMaterial> material)
    {
        HittableFactory& factory = instance();

        auto it = factory._hittableMap.find(name);
        if (it == factory._hittableMap.end())
        {
            THROW_HITTABLEFACTORY_EXCEPTION("Hittable not found: " + name);
        }

        return it->second(data, material);
    }

    void HittableFactory::loadPlugin(const std::string& path)
    {
        void* handle = dlopen(path.c_str(), RTLD_LAZY);
        if (!handle)
        {
            throw std::runtime_error("Could not load plugin: " + path);
        }

        using PluginRegister = void(*)();
        PluginRegister regFunc = reinterpret_cast<PluginRegister>(dlsym(handle, "register_plugin"));
        if (!regFunc)
        {
            dlclose(handle);
            throw std::runtime_error("register_plugin() not found in plugin: " + path);
        }

        regFunc();
        _handles.push_back(handle);
    }

    void HittableFactory::initPlugins()
    {
        for (const auto& entry : std::filesystem::directory_iterator("plugins/Materials"))
        {
            if (entry.path().extension() == ".so")
            {
                try
                {
                    loadPlugin(entry.path().c_str());
                } catch (const std::exception &e)
                {
                    std::cerr << "Invalid Materials : " << entry.path().c_str() << std::endl;
                }
            }
        }
        for (const auto& entry : std::filesystem::directory_iterator("plugins/Hittables"))
        {
            if (entry.path().extension() == ".so")
            {
                try
                {
                    loadPlugin(entry.path().c_str());
                } catch (const std::exception &e)
                {
                    std::cerr << "Invalid Hittables : " << entry.path().c_str() << std::endl;
                }
            }
        }
    }
}
