#pragma once

#include <string_view>

#ifndef yyFlexLexer
    #include <FlexLexer.h>
#endif

#include "crc.tab.hh"

class Lexer final : public yyFlexLexer {
    std::size_t row_ = 1, col_ = 1;

    void nextRow() noexcept;
    void nextCol(std::size_t step = 1) noexcept;

    void processUnknow();

#ifndef LEXER_PRINT_TOKENS_
    int processLiteralInt(std::size_t step) noexcept;
    int processLiteralFloat(std::size_t step) noexcept;
    int processLiteralString(std::size_t step) noexcept;
    int processLiteralChar(std::size_t step) noexcept;

    int processComment(std::size_t step) noexcept;
    int processCommentBlock(std::size_t step) noexcept;

    int processKWFunc(std::size_t step) noexcept;
    int processKWLet(std::size_t step) noexcept;
    int processKWRef(std::size_t step) noexcept;
    int processKWReturn(std::size_t step) noexcept;
    int processKWNew(std::size_t step) noexcept;
    int processKWClass(std::size_t step) noexcept;
    int processKWOperator(std::size_t step) noexcept;
    int processKWImport(std::size_t step) noexcept;
    int processKWThrow(std::size_t step) noexcept;
    int processKWIf(std::size_t step) noexcept;
    int processKWElse(std::size_t step) noexcept;
    int processKWIn(std::size_t step) noexcept;
    int processKWFor(std::size_t step) noexcept;
    int processKWWhile(std::size_t step) noexcept;
    int processKWNull(std::size_t step) noexcept;
    int processKWTrue(std::size_t step) noexcept;
    int processKWFalse(std::size_t step) noexcept;

    int processColon(std::size_t step) noexcept;
    int processLeftArrow(std::size_t step) noexcept;
    int processMove(std::size_t step) noexcept;

    int processPlus(std::size_t step) noexcept;
    int processMinus(std::size_t step) noexcept;
    int processMultiplication(std::size_t step) noexcept;
    int processDivision(std::size_t step) noexcept;
    int processAssignment(std::size_t step) noexcept;
    int processLess(std::size_t step) noexcept;
    int processGreater(std::size_t step) noexcept;
    int processRemainder(std::size_t step) noexcept;

    int processPlusAssingment(std::size_t step) noexcept;
    int processMinusAssingment(std::size_t step) noexcept;
    int processMultiplicationAssingment(std::size_t step) noexcept;
    int processDivisionAssingment(std::size_t step) noexcept;
    int processRemainderAssingment(std::size_t step) noexcept;
    int processLessEqual(std::size_t step) noexcept;
    int processGreaterEqual(std::size_t step) noexcept;
    int processEqual(std::size_t step) noexcept;
    int processNotEqual(std::size_t step) noexcept;

    int processLogicalNot(std::size_t step) noexcept;
    int processLogicalOr(std::size_t step) noexcept;
    int processLogicalAnd(std::size_t step) noexcept;

    int processBitwiseNot(std::size_t step) noexcept;
    int processBitwiseAnd(std::size_t step) noexcept;
    int processBitwiseOr(std::size_t step) noexcept;
    int processBitwiseXor(std::size_t step) noexcept;
    int processBitwiseLeft(std::size_t step) noexcept;
    int processBitwiseRight(std::size_t step) noexcept;

    int processBitwiseAndAssingment(std::size_t step) noexcept;
    int processBitwiseOrAssingment(std::size_t step) noexcept;
    int processBitwiseXorAssingment(std::size_t step) noexcept;
    int processBitwiseLeftAssingment(std::size_t step) noexcept;
    int processBitwiseRightAssingment(std::size_t step) noexcept;

    int processIncrement(std::size_t step) noexcept;
    int processDecrement(std::size_t step) noexcept;

    int processLP(std::size_t step) noexcept;
    int processRP(std::size_t step) noexcept;
    int processLB(std::size_t step) noexcept;
    int processRB(std::size_t step) noexcept;
    int processLS(std::size_t step) noexcept;
    int processRS(std::size_t step) noexcept;

    int processComma(std::size_t step) noexcept;
    int processScolon(std::size_t step) noexcept;
    int processDot(std::size_t step) noexcept;

    int processName(std::size_t step) noexcept;
#else
    void print(const std::string_view& token);

    int processLiteralInt(std::size_t step);
    int processLiteralFloat(std::size_t step);
    int processLiteralString(std::size_t step);
    int processLiteralChar(std::size_t step);

    int processComment(std::size_t step);
    int processCommentBlock(std::size_t step);

    int processKWFunc(std::size_t step);
    int processKWLet(std::size_t step);
    int processKWRef(std::size_t step);
    int processKWReturn(std::size_t step);
    int processKWNew(std::size_t step);
    int processKWClass(std::size_t step);
    int processKWOperator(std::size_t step);
    int processKWImport(std::size_t step);
    int processKWThrow(std::size_t step);
    int processKWIf(std::size_t step);
    int processKWElse(std::size_t step);
    int processKWIn(std::size_t step);
    int processKWFor(std::size_t step);
    int processKWWhile(std::size_t step);
    int processKWNull(std::size_t step);
    int processKWTrue(std::size_t step);
    int processKWFalse(std::size_t step);

    int processColon(std::size_t step);
    int processLeftArrow(std::size_t step);
    int processMove(std::size_t step);

    int processPlus(std::size_t step);
    int processMinus(std::size_t step);
    int processMultiplication(std::size_t step);
    int processDivision(std::size_t step);
    int processAssignment(std::size_t step);
    int processLess(std::size_t step);
    int processGreater(std::size_t step);
    int processRemainder(std::size_t step);

    int processPlusAssingment(std::size_t step);
    int processMinusAssingment(std::size_t step);
    int processMultiplicationAssingment(std::size_t step);
    int processDivisionAssingment(std::size_t step);
    int processRemainderAssingment(std::size_t step);
    int processLessEqual(std::size_t step);
    int processGreaterEqual(std::size_t step);
    int processEqual(std::size_t step);
    int processNotEqual(std::size_t step);

    int processLogicalNot(std::size_t step);
    int processLogicalOr(std::size_t step);
    int processLogicalAnd(std::size_t step);

    int processBitwiseNot(std::size_t step);
    int processBitwiseAnd(std::size_t step);
    int processBitwiseOr(std::size_t step);
    int processBitwiseXor(std::size_t step);
    int processBitwiseLeft(std::size_t step);
    int processBitwiseRight(std::size_t step);

    int processBitwiseAndAssingment(std::size_t step);
    int processBitwiseOrAssingment(std::size_t step);
    int processBitwiseXorAssingment(std::size_t step);
    int processBitwiseLeftAssingment(std::size_t step);
    int processBitwiseRightAssingment(std::size_t step);

    int processIncrement(std::size_t step);
    int processDecrement(std::size_t step);

    int processLP(std::size_t step);
    int processRP(std::size_t step);
    int processLB(std::size_t step);
    int processRB(std::size_t step);
    int processLS(std::size_t step);
    int processRS(std::size_t step);

    int processComma(std::size_t step);
    int processScolon(std::size_t step);
    int processDot(std::size_t step);

    int processName(std::size_t step);
#endif

public:
    Lexer(std::istream& is);

    int yylex() override;
};
