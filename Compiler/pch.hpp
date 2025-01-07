#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <filesystem>
#include "clang/AST/AST.h"
#include <clang/AST/Type.h>
#include <clang/AST/Decl.h>
#include <clang/AST/ASTContext.h>
#include <clang/Tooling/Tooling.h>
#include "clang/Tooling/Refactoring.h"
#include "clang/Rewrite/Core/Rewriter.h"
#include <clang/ASTMatchers/ASTMatchers.h>
#include "clang/Frontend/FrontendActions.h"
#include "clang/Frontend/CompilerInstance.h"
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/Tooling/CommonOptionsParser.h>
#include <clang/Tooling/CompilationDatabase.h>
#include <clang/Frontend/FrontendAction.h>
#include <clang/Basic/Diagnostic.h>
#include <llvm/Support/raw_ostream.h>

using namespace clang;
using namespace clang::tooling;
using namespace clang::ast_matchers;
namespace fs = std::filesystem;


namespace Analysis {

    template<class T>
    std::string Array2String(T const& arr) {
        std::string s;
        for (auto& u : arr) {
            s += u;
            s += ' ';
        }
        return s;
    }

    struct Field {
        std::string                 name;
        std::string                 initializer;

        std::string                 access;
        std::string                 type;

        std::set<std::string>       options;

        bool                        isConst{ false };
        bool                        isStatic{ false };
        bool                        isReference{ false };
        bool                        isPointer{ false };

        void Print() {
            std::cout << access << ' ' << name << ' ' << '{' << initializer << '}';
        }
    };

    struct Function {
        std::string                 access;
        std::set<std::string>       mods;
        std::string                 type;
        std::string                 name;
        bool                        isNotFunc;
        std::string                 initializer;
        llvm::ArrayRef<clang::ParmVarDecl*>       params;

        std::set<std::string>       options;

        void Print() {
            std::cout << access << ' ' << Array2String(mods) << ' ' << type << ' ' << name << " (" << ' ' << "){}";
        }
    };

    struct Class {

        struct BaseClass {
            BaseClass(std::string_view _name, std::string_view _access) : name(_name), access(_access) {}
            std::string name;
            std::string access;
        };

        std::string             name;
        std::string             path;
        size_t                  line;
        size_t                  column;
        std::set<std::string>   options;
        std::list<BaseClass>    bases;
        std::list<Field>        fields;
        std::list<Function>     funcs;
        bool                    isComponent;
        bool                    isAbstract{ false };
        bool                    isRewrite{ false };


        void Print() {
            std::cout << "class " << name << " : ";

            for (auto& u : bases) {
                std::cout << u.access << ' ' << u.name << ", ";
            }

            std::cout << "{ \n";

            for (auto& u : fields) {
                std::cout << "  ";
                u.Print();
                std::cout << '\n';
            }

            for (auto& u : funcs) {
                std::cout << "  ";
                u.Print();
                std::cout << '\n';
            }

            std::cout << "}; ";
        }
    };

    struct Enum {


        std::string             name;
        std::string             type;
        std::string             path;
        std::list<std::string>  fields;
    };

    std::map<std::string, Class> classes;
    std::map<std::string, Enum> enums;

    void GetVarsFromClass(std::list<Analysis::Field>& fields, std::string name) {

        if (!Analysis::classes[name].bases.empty()) {
            for (auto& u : Analysis::classes[name].bases) {
                GetVarsFromClass(fields, u.name);
            }
        }

        for (auto& u : Analysis::classes[name].fields) {
            fields.push_back(u);
        }
    }

    std::string GetVarsFromClass(std::string name) {
        std::list<Analysis::Field> fields;
        GetVarsFromClass(fields, name);

        std::string out;
        for (auto& u : fields) {
            out += "  " + u.access + ' ' + u.name + " { " + (u.initializer.empty() ? (u.type + "()") : u.initializer) + " }\n";
        }
        return out;
    }
}