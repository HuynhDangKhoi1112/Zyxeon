#pragma once

#include "ast.h"

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>

class LLVMBackend {
public:
    explicit LLVMBackend(const ParentNode& ast) : ast_(ast) {}

    std::string generate_ir() const {
        llvm::LLVMContext context;
        llvm::Module module("zyxeon", context);
        llvm::IRBuilder<> builder(context);
        auto* i32 = llvm::Type::getInt32Ty(context);

        auto* printf_type = llvm::FunctionType::get(
            i32, {llvm::PointerType::getUnqual(context)}, true);
        auto* printf_function = llvm::Function::Create(
            printf_type, llvm::Function::ExternalLinkage, "printf", module);

        auto* main_type = llvm::FunctionType::get(i32, false);
        auto* main_function = llvm::Function::Create(
            main_type, llvm::Function::ExternalLinkage, "main", module);
        auto* entry = llvm::BasicBlock::Create(context, "entry", main_function);
        builder.SetInsertPoint(entry);

        std::unordered_map<std::string, llvm::Value*> variables;
        for (const auto& statement : ast_.children) {
            if (!statement) {
                throw std::runtime_error("LLVM backend: program contains an empty statement.");
            }

            if (const auto* let = dynamic_cast<const LetStmt*>(statement.get())) {
                emit_let(*let, builder, variables);
            } else if (const auto* out = dynamic_cast<const OutStmt*>(statement.get())) {
                emit_out(*out, builder, variables, *printf_function);
            } else {
                throw std::runtime_error("LLVM backend: unsupported statement in AST.");
            }
        }

        builder.CreateRet(llvm::ConstantInt::get(i32, 0));
        if (llvm::verifyModule(module, &llvm::errs())) {
            throw std::runtime_error("LLVM backend generated invalid LLVM IR.");
        }

        std::string output;
        llvm::raw_string_ostream stream(output);
        module.print(stream, nullptr);
        stream.flush();
        return output;
    }

private:
    const ParentNode& ast_;

    static llvm::Value* resolve(const IdentNode& ident,
                                const std::unordered_map<std::string, llvm::Value*>& variables) {
        const auto found = variables.find(ident.ident);
        if (found == variables.end()) {
            throw std::runtime_error("LLVM backend: variable '" + ident.ident +
                                     "' has no earlier definition.");
        }
        return found->second;
    }

    static llvm::Value* emit_value(
        const std::variant<std::unique_ptr<ValueNode>, std::unique_ptr<IdentNode>>& expression,
        llvm::IRBuilder<>& builder,
        const std::unordered_map<std::string, llvm::Value*>& variables) {
        return std::visit([&](const auto& value) -> llvm::Value* {
            using Expression = std::decay_t<decltype(value)>;
            if (!value) {
                throw std::runtime_error("LLVM backend: let statement has no value.");
            }
            if constexpr (std::is_same_v<Expression, std::unique_ptr<ValueNode>>) {
                return llvm::ConstantInt::get(
                    llvm::Type::getInt32Ty(builder.getContext()),
                    std::get<std::uint32_t>(value->value));
            } else {
                return resolve(*value, variables);
            }
        }, expression);
    }

    static void emit_let(const LetStmt& let, llvm::IRBuilder<>& builder,
                         std::unordered_map<std::string, llvm::Value*>& variables) {
        if (!let.ident) {
            throw std::runtime_error("LLVM backend: let statement has no variable name.");
        }
        const std::string& name = let.ident->ident;
        if (variables.find(name) != variables.end()) {
            throw std::runtime_error("LLVM backend: duplicate variable '" + name + "'.");
        }
        variables.emplace(name, emit_value(let.value, builder, variables));
    }

    static void emit_out(const OutStmt& out, llvm::IRBuilder<>& builder,
                         const std::unordered_map<std::string, llvm::Value*>& variables,
                         llvm::Function& printf_function) {
        llvm::Value* value = std::visit([&](const auto& expression) -> llvm::Value* {
            using Expression = std::decay_t<decltype(expression)>;
            if constexpr (std::is_same_v<Expression, ValueNode>) {
                return llvm::ConstantInt::get(
                    llvm::Type::getInt32Ty(builder.getContext()),
                    std::get<std::uint32_t>(expression.value));
            } else {
                return resolve(expression, variables);
            }
        }, out.value);

        auto* format = builder.CreateGlobalString("%u\n", ".fmt");
        builder.CreateCall(&printf_function, {format, value});
    }
};
