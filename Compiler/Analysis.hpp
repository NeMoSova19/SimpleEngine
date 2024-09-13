#pragma once
#include "pch.hpp"

struct UnitAnalyser {
    UnitAnalyser(const SourceManager* sm, const LangOptions& opts)
        : _sm(sm), _opts(opts) {
    }

    void handle_class(const CXXRecordDecl* c) {
        add_class(c);
    }

    void handle_enum(const EnumDecl* e) {
        add_enum(e);
    }

    const SourceManager* _sm;
    const LangOptions& _opts;

private:
    static inline std::mutex single;

    bool HasComponentInBasic(const CXXRecordDecl* Class) {
        if (!Class->hasDefinition()) {
            return false;
        }

        for (const auto& Base : Class->bases()) {
            const CXXRecordDecl* BaseDecl = Base.getType()->getAsCXXRecordDecl();
            if (BaseDecl) {
                if (BaseDecl->getNameAsString() == "Component") return true;

                if (HasComponentInBasic(BaseDecl)) return true;
            }
        }
        return false;
    }

    bool isAbstractClass(const CXXRecordDecl* c) {
        //if (c->isAbstract()) {
        //    return true;
        //}
        //
        //for (const auto* m : c->methods()) {
        //    // ѕолучаем сигнатуру метода.
        //    const clang::FunctionProtoType* proto = m->getType()->getAs<clang::FunctionProtoType>();
        //
        //    // ѕровер€ем, есть ли в сигнатуре "= 0".
        //    if (proto && proto->hasTrailingReturn()) {
        //        return true;
        //    }
        //}

        return false;
    }

    void add_enum(const EnumDecl* e) {
        if (_sm->getFileID(e->getLocation()) != _sm->getMainFileID()) return;

        Analysis::Enum _enum;
        
        _enum.name = e->getQualifiedNameAsString();

        _enum.type = e->getIntegerType().getAsString();

        clang::SourceLocation Loc = e->getLocation();
        clang::FullSourceLoc FullLoc(Loc, *_sm);
        clang::PresumedLoc PLoc = FullLoc.getPresumedLoc();

        _enum.path = PLoc.getFilename();

        for (const auto* enumConstant : e->enumerators()) {
            _enum.fields.emplace_back(enumConstant->getNameAsString());
        }

        Analysis::enums[_enum.name] = _enum;
    }

    void add_class(const CXXRecordDecl* c) {
        Analysis::Class _class;

        _class.isComponent = HasComponentInBasic(c);

        clang::SourceLocation Loc = c->getLocation();
        clang::FullSourceLoc FullLoc(Loc, *_sm);
        clang::PresumedLoc PLoc = FullLoc.getPresumedLoc();

        _class.isAbstract = isAbstractClass(c);

        _class.name = c->getQualifiedNameAsString();
        _class.path = PLoc.getFilename();
        _class.line = PLoc.getLine();
        _class.column = PLoc.getColumn();

        for (auto& u : c->getAttrs()) {
            if (auto* annotateAttr = llvm::dyn_cast<AnnotateAttr>(u)) {
                _class.options.insert(annotateAttr->getAnnotation().str());
            }
        }

        for (auto& b : c->bases()) {
            auto acc = GetAccess(b.getAccessSpecifier());
            auto rec = b.getType()->getAsRecordDecl();
            std::string name;
            if(rec)
                name = rec->getQualifiedNameAsString();
            _class.bases.emplace_back(name, acc);
        }


        for (auto&& d : c->getPrimaryContext()->decls()) {

            if (const auto* f = dyn_cast<FieldDecl>(d)) {

                _class.fields.push_back(RegField(f));

            }
            else if (const auto* v = dyn_cast<VarDecl>(d)) {

                _class.fields.push_back(RegField(v));

            }
            //else if (const auto* f = dyn_cast<FunctionDecl>(d)) {
            //
            //    _class.funcs.push_back(RegFunction(f, c->getNameAsString()));
            //
            //}
            //else if (const auto* nc = dyn_cast<CXXRecordDecl>(d)) {
            //    //clang::SourceLocation Loc1 = nc->getLocation();
            //    //clang::FullSourceLoc  FullLoc1(Loc1, *_sm);
            //    //clang::PresumedLoc    PLoc1 = FullLoc1.getPresumedLoc();
            //    //std::cout << "Find some " << c->getNameAsString() << " | " << " line: " << PLoc1.getLine() << " column: " << PLoc1.getColumn() << '\n';
            //}
            //else if (const auto* ne = dyn_cast<EnumDecl>(d)) {
            //    
            //}
        }
        if (!Analysis::classes.contains(_class.name) || (Analysis::classes.contains(_class.name) && (_sm->getFileID(c->getLocation()) == _sm->getMainFileID())))
        {
            single.lock();
            Analysis::classes[_class.name] = _class;
            single.unlock();
        }
    }


    Analysis::Field RegField(const ValueDecl* v) {

        Analysis::Field field;
        field.access = GetAccess(v->getAccess());
        field.type = Type2String(v->getType());
        field.name = v->getNameAsString();
        field.initializer = GetInitializer(v);

        if (v->getType()->isPointerType()) {
            field.isPointer = true;
        }

        if (v->getType()->isReferenceType()) {
            field.isReference = true;
        }

        if (v->getType().isConstQualified()) {
            field.isConst = true;
        }

        if (isa<VarDecl>(v)) {
            field.isStatic = true;
        }

        for (auto& u : v->getAttrs()) {
            if (auto* annotateAttr = llvm::dyn_cast<AnnotateAttr>(u)) {
                field.options.insert(annotateAttr->getAnnotation().str());
            }
        }

        return field;
    }

    Analysis::Function RegFunction(const FunctionDecl* f, const std::string& class_name) {
        Analysis::Function func;

        func.name = f->getNameAsString();
        func.isNotFunc =
            func.name == class_name ||                                                  // constructor
            (func.name.find(class_name, 1) == 1 && func.name[0] == '~') ||  // destructor
            func.name.find("operator") == 0;                                      // operator


        func.access = GetAccess(f->getAccess());
        //GetConstStatic(f);
        func.params = f->parameters();

        if (func.isNotFunc) {
            func.type = "";
        }
        else {
            func.type = f->getDeclaredReturnType().getAsString();
        }

        for (auto& u : f->getAttrs()) {
            if (auto* annotateAttr = llvm::dyn_cast<AnnotateAttr>(u)) {
                func.options.insert(annotateAttr->getAnnotation().str());
            }
        }

        //std::cout << "Params ";
        //for (auto&& p : params) { Type2String(p->getType(), true); }
        //std::cout << '\n';
        return func;
    }

    std::string GetInitializer(const ValueDecl* v) {

        auto lambda = [&](const Expr* expr) {
            std::string initStr;
            llvm::raw_string_ostream rso(initStr);
            expr->printPretty(rso, nullptr, PrintingPolicy(_opts));
            std::string out = rso.str();

            if (out[0] == '{') return out.substr(1, out.size() - 2);
            return out;
            };

        if (const auto* varDecl = llvm::dyn_cast<VarDecl>(v)) {
            if (const Expr* initExpr = varDecl->getInit()) {
                return lambda(initExpr);
            }
        }
        if (const auto* f = dyn_cast<FieldDecl>(v)) {
            if (const Expr* initExpr = f->getInClassInitializer()) {
                return lambda(initExpr);
            }
        }
        return "";
    }

    static inline std::string GetAccess(AccessSpecifier access) {
        switch (access) {
        case clang::AS_public:
            return "Public";
        case clang::AS_protected:
            return "Protected";
        case clang::AS_private:
            return "Private";
        default:
            return "None";
        }
    }

    static inline void GetConstStatic(Analysis::Field& field, const ValueDecl* decl) {

        //if (const auto* f = dyn_cast<FunctionDecl>(decl)) {
        //    if (dyn_cast<FunctionType>(decl->getType())->isConst()) {
        //        acc.insert("Const");
        //    }
        //    if (f->isStatic()) {
        //        acc.insert("Static");
        //    }
        //}

        
    }

    inline std::string Type2String(QualType type, bool remove_cvref = false) const {
        const PrintingPolicy pp(_opts);

        SplitQualType split;

        if (remove_cvref) {
            type = type.getNonReferenceType();
            split = type.split();
            split.Quals.removeCVRQualifiers();
        }
        else {
            split = type.split();
        }
        return QualType::getAsString(split, pp);
    }
};


class AstCallback : public MatchFinder::MatchCallback {
public:
    AstCallback(Rewriter& Rewrite) : Rewrite(Rewrite) {}

    void run(const MatchFinder::MatchResult& result) final {
        UnitAnalyser builder(result.SourceManager, result.Context->getLangOpts());

        if (const auto* c = result.Nodes.getNodeAs<CXXRecordDecl>("c"))
        {
            if (!c->isLambda())
            {
                builder.handle_class(c);
                Add(c);
            }
        }
        else if (const auto* e = result.Nodes.getNodeAs<EnumDecl>("e"))
        {
            builder.handle_enum(e);
        }
        else
        {
            throw std::runtime_error("Unreachable case");
        }
    }

    SourceLocation FindLocWithLeftBracket(const SourceManager& SM, SourceLocation Loc) {
        const char* chr = SM.getCharacterData(Loc);
        SourceLocation::IntTy shift{ 0 };
        while (true) {
            if (*chr == '{') break;
            ++chr;
            ++shift;
        }
        return Loc.getLocWithOffset(shift);
    }

    void Add(const CXXRecordDecl* ClassDecl) {
        const SourceManager& SM = Rewrite.getSourceMgr();

        if (SM.getFileID(ClassDecl->getLocation()) != SM.getMainFileID()) return;

        auto name = ClassDecl->getQualifiedNameAsString();
        if (Analysis::classes[name].isAbstract) return;
        Analysis::classes[name].isRewrite = true;

        auto BeginLoc = ClassDecl->bases_begin();  // если есть базовые классы, то указывает на начало их
        if (BeginLoc && BeginLoc->getBeginLoc().isValid()) {
            Rewrite.InsertTextBefore(BeginLoc->getBeginLoc(), " public virtual BasicClass, ");
        }
        else {
            SourceLocation BeginLoc2 = ClassDecl->getBeginLoc();
            SourceLocation LeftBracket = FindLocWithLeftBracket(SM, BeginLoc2);
            Rewrite.InsertTextBefore(LeftBracket, " : public virtual BasicClass ");
        }

        SourceLocation EndLoc = ClassDecl->getEndLoc(); // указывает на конец класса перед закрывающейс€ скобкой
        if (EndLoc.isValid()) {
            Rewrite.InsertTextBefore(EndLoc, R"(
public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
)");
        }
    }

private:
    Rewriter& Rewrite;
};

#include <Engine/System/Logger.hpp>

class CustomDiagnosticConsumer : public DiagnosticConsumer {
public:
    void HandleDiagnostic(DiagnosticsEngine::Level DiagLevel, const Diagnostic& Info) override {
        // ѕреобразование диагностического сообщени€ в строку
        SmallString<100> OutStr;
        Info.FormatDiagnostic(OutStr);
        auto Loc = Info.getLocation();
        auto& _sm = Info.getSourceManager();

        clang::FullSourceLoc FullLoc(Loc, _sm);
        clang::PresumedLoc PLoc = FullLoc.getPresumedLoc();

        std::string path = PLoc.getFilename();
        uint32_t line = PLoc.getLine();
        uint32_t column = PLoc.getColumn();

        switch (DiagLevel) {
        case DiagnosticsEngine::Level::Warning:
        {
            Logger::LogWarn(OutStr.c_str());
        }
            break;
        case DiagnosticsEngine::Level::Error:
        case DiagnosticsEngine::Level::Fatal:
        {
            Logger::LogErr(path + ' ' + OutStr.c_str());
            throw std::exception();
        }
            break;
        default:
            break;
        }
    }
};

class AnalyzeAndRewriteAction : public ASTFrontendAction {
public:
    AnalyzeAndRewriteAction() = default;

    void EndSourceFileAction() override {
        SourceManager& SM = TheRewriter.getSourceMgr();
        OptionalFileEntryRef FileEntry = SM.getFileEntryRefForID(SM.getMainFileID());
        StringRef NewFileName = FileEntry->getName();

        std::error_code EC;
        llvm::raw_fd_ostream OutFile(NewFileName, EC, llvm::sys::fs::OF_None);
        if (EC) {
            llvm::errs() << "Could not open file: " << NewFileName << "\n";
            return;
        }

        TheRewriter.getEditBuffer(SM.getMainFileID()).write(OutFile);
    }

    void ExecuteAction() override {
        CompilerInstance& CI = getCompilerInstance();
        CustomDiagnosticConsumer* DiagConsumer = new CustomDiagnosticConsumer();

        // «амена стандартного обработчика на наш
        CI.getDiagnostics().setClient(DiagConsumer, /*ShouldOwnClient=*/true);

        // ѕродолжаем стандартное выполнение
        ASTFrontendAction::ExecuteAction();
    }


    std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance& CI, StringRef file) override {
        TheRewriter.setSourceMgr(CI.getSourceManager(), CI.getLangOpts());
        MatchFinder* Finder = new MatchFinder();
        AstCallback* Handler = new AstCallback(TheRewriter);

        //Finder->addMatcher(cxxRecordDecl(isClassOrStructSimple()).bind("c"), Handler);
        Finder->addMatcher(cxxRecordDecl(isDefinition(), unless(isExpansionInSystemHeader())).bind("c"), Handler);

        Finder->addMatcher(enumDecl(unless(isExpansionInSystemHeader())).bind("e"), Handler);

        return std::unique_ptr<ASTConsumer>(Finder->newASTConsumer());

        //        MatchFinder _finder;
//        AstCallback _ast_callback;
//
//        //_finder.addMatcher(cxxRecordDecl(isClassOrStruct()).bind("c"), &_ast_callback);
//        static const auto class_matcher = cxxRecordDecl(isDefinition(), unless(isExpansionInSystemHeader())).bind("c");
//        _finder.addMatcher(class_matcher, &_ast_callback);
//
//        static const auto enum_matcher = enumDecl(unless(isExpansionInSystemHeader())).bind("e");
//        _finder.addMatcher(enum_matcher, &_ast_callback);
//
//        return Tool.run(newFrontendActionFactory(&_finder).get());

    }

private:
    Rewriter TheRewriter;
};