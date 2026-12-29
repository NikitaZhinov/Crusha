#include "lexer.hpp"

import std;

void Lexer::nextRow() noexcept {
    ++row_;
    col_ = 1;
}

void Lexer::nextCol(std::size_t step) noexcept {
    col_ += step;
}

void Lexer::processUnknow() {
    throw std::runtime_error("unknow token");
}

#ifndef LEXER_PRINT_TOKENS_

int Lexer::processLiteralInt(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LITERAL_INT;
}

int Lexer::processLiteralFloat(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LITERAL_FLOAT;
}

int Lexer::processLiteralString(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LITERAL_STRING;
}

int Lexer::processLiteralChar(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LITERAL_CHAR;
}

//int Lexer::processComment(std::size_t step) noexcept {
//    nextCol(step);
//    return yy::parser::token_type::COMMENT;
//}
//
//int Lexer::processCommentBlock(std::size_t step) noexcept {
//    nextCol(step);
//    return yy::parser::token_type::COMMENT_BLOCK;
//}

int Lexer::processKWFunc(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_FUNC;
}

int Lexer::processKWLet(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_LET;
}

int Lexer::processKWRef(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_REF;
}

int Lexer::processKWReturn(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_RETURN;
}

int Lexer::processKWNew(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_NEW;
}

int Lexer::processKWClass(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_CLASS;
}

int Lexer::processKWOperator(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_OPERATOR;
}

int Lexer::processKWImport(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_IMPORT;
}

int Lexer::processKWThrow(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_THROW;
}

int Lexer::processKWIf(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_IF;
}

int Lexer::processKWElse(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_ELSE;
}

int Lexer::processKWIn(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_IN;
}

int Lexer::processKWFor(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_FOR;
}

int Lexer::processKWWhile(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_WHILE;
}

int Lexer::processKWNull(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_NULL;
}

int Lexer::processKWTrue(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_TRUE;
}

int Lexer::processKWFalse(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::KW_FALSE;
}

int Lexer::processColon(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::COLON;
}

int Lexer::processLeftArrow(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LEFT_ARROW;
}

int Lexer::processMove(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::MOVE;
}

int Lexer::processPlus(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::PLUS;
}

int Lexer::processMinus(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::MINUS;
}

int Lexer::processMultiplication(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::MULTIPLICATION;
}

int Lexer::processDivision(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::DIVISION;
}

int Lexer::processAssignment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::ASSIGNMENT;
}

int Lexer::processLess(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LESS;
}

int Lexer::processGreater(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::GREATER;
}

int Lexer::processRemainder(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::REMAINDER;
}

int Lexer::processPlusAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::PLUS_ASSIGNMENT;
}

int Lexer::processMinusAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::MINUS_ASSIGNMENT;
}

int Lexer::processMultiplicationAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::MULTIPLICATION_ASSIGNMENT;
}

int Lexer::processDivisionAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::DIVISION_ASSIGNMENT;
}

int Lexer::processRemainderAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::REMAINDER_ASSIGNMENT;
}

int Lexer::processLessEqual(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LESS_EQUAL;
}

int Lexer::processGreaterEqual(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::GREATER_EQUAL;
}

int Lexer::processEqual(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::EQUAL;
}

int Lexer::processNotEqual(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::NOT_EQUAL;
}

int Lexer::processLogicalNot(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LOGICAL_NOT;
}

int Lexer::processLogicalOr(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LOGICAL_OR;
}

int Lexer::processLogicalAnd(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LOGICAL_AND;
}

int Lexer::processBitwiseNot(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_NOT;
}

int Lexer::processBitwiseAnd(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_AND;
}

int Lexer::processBitwiseOr(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_OR;
}

int Lexer::processBitwiseXor(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_XOR;
}

int Lexer::processBitwiseLeft(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_LEFT;
}

int Lexer::processBitwiseRight(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_RIGHT;
}

int Lexer::processBitwiseAndAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_AND_ASSIGNMENT;
}

int Lexer::processBitwiseOrAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_OR_ASSIGNMENT;
}

int Lexer::processBitwiseXorAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_XOR_ASSIGNMENT;
}

int Lexer::processBitwiseLeftAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_LEFT_ASSIGNMENT;
}

int Lexer::processBitwiseRightAssingment(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::BITWISE_RIGHT_ASSIGNMENT;
}

int Lexer::processIncrement(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::INCREMENT;
}

int Lexer::processDecrement(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::DECREMENT;
}

int Lexer::processLP(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LP;
}

int Lexer::processRP(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::RP;
}

int Lexer::processLB(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LB;
}

int Lexer::processRB(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::RB;
}

int Lexer::processLS(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::LS;
}

int Lexer::processRS(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::RS;
}

int Lexer::processComma(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::COMMA;
}

int Lexer::processScolon(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::SCOLON;
}

int Lexer::processDot(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::DOT;
}

int Lexer::processName(std::size_t step) noexcept {
    nextCol(step);
    return yy::parser::token_type::NAME;
}

#else

void Lexer::print(const std::string_view& token) {
    std::println("{}:{}\t{}\t- {}", row_, col_, yytext, token);
}

int Lexer::processLiteralInt(std::size_t step) {
    nextCol(step);
    print("LITERAL_INT");
    return yy::parser::token_type::LITERAL_INT;
}

int Lexer::processLiteralFloat(std::size_t step) {
    nextCol(step);
    print("LITERAL_FLOAT");
    return yy::parser::token_type::LITERAL_FLOAT;
}

int Lexer::processLiteralString(std::size_t step) {
    nextCol(step);
    print("LITERAL_STRING");
    return yy::parser::token_type::LITERAL_STRING;
}

int Lexer::processLiteralChar(std::size_t step) {
    nextCol(step);
    print("LITERAL_CHAR");
    return yy::parser::token_type::LITERAL_CHAR;
}

//int Lexer::processComment(std::size_t step) {
//    nextCol(step);
//    print("COMMENT");
//    return yy::parser::token_type::COMMENT;
//}

//int Lexer::processCommentBlock(std::size_t step) {
//    nextCol(step);
//    print("COMMENT_BLOCK");
//    return yy::parser::token_type::COMMENT_BLOCK;
//}

int Lexer::processKWFunc(std::size_t step) {
    nextCol(step);
    print("KW_FUNC");
    return yy::parser::token_type::KW_FUNC;
}

int Lexer::processKWLet(std::size_t step) {
    nextCol(step);
    print("KW_LET");
    return yy::parser::token_type::KW_LET;
}

int Lexer::processKWRef(std::size_t step) {
    nextCol(step);
    print("KW_REF");
    return yy::parser::token_type::KW_REF;
}

int Lexer::processKWReturn(std::size_t step) {
    nextCol(step);
    print("KW_RETURN");
    return yy::parser::token_type::KW_RETURN;
}

int Lexer::processKWNew(std::size_t step) {
    nextCol(step);
    print("KW_NEW");
    return yy::parser::token_type::KW_NEW;
}

int Lexer::processKWClass(std::size_t step) {
    nextCol(step);
    print("KW_CLASS");
    return yy::parser::token_type::KW_CLASS;
}

int Lexer::processKWOperator(std::size_t step) {
    nextCol(step);
    print("KW_OPERATOR");
    return yy::parser::token_type::KW_OPERATOR;
}

int Lexer::processKWImport(std::size_t step) {
    nextCol(step);
    print("KW_IMPORT");
    return yy::parser::token_type::KW_IMPORT;
}

int Lexer::processKWThrow(std::size_t step) {
    nextCol(step);
    print("KW_THROW");
    return yy::parser::token_type::KW_THROW;
}

int Lexer::processKWIf(std::size_t step) {
    nextCol(step);
    print("KW_IF");
    return yy::parser::token_type::KW_IF;
}

int Lexer::processKWElse(std::size_t step) {
    nextCol(step);
    print("KW_ELSE");
    return yy::parser::token_type::KW_ELSE;
}

int Lexer::processKWIn(std::size_t step) {
    nextCol(step);
    print("KW_IN");
    return yy::parser::token_type::KW_IN;
}

int Lexer::processKWFor(std::size_t step) {
    nextCol(step);
    print("KW_FOR");
    return yy::parser::token_type::KW_FOR;
}

int Lexer::processKWWhile(std::size_t step) {
    nextCol(step);
    print("KW_WHILE");
    return yy::parser::token_type::KW_WHILE;
}

int Lexer::processKWNull(std::size_t step) {
    nextCol(step);
    print("KW_NULL");
    return yy::parser::token_type::KW_NULL;
}

int Lexer::processKWTrue(std::size_t step) {
    nextCol(step);
    print("KW_TRUE");
    return yy::parser::token_type::KW_TRUE;
}

int Lexer::processKWFalse(std::size_t step) {
    nextCol(step);
    print("KW_FALSE");
    return yy::parser::token_type::KW_FALSE;
}

int Lexer::processColon(std::size_t step) {
    nextCol(step);
    print("COLON");
    return yy::parser::token_type::COLON;
}

int Lexer::processLeftArrow(std::size_t step) {
    nextCol(step);
    print("LEFT_ARROW");
    return yy::parser::token_type::LEFT_ARROW;
}

int Lexer::processMove(std::size_t step) {
    nextCol(step);
    print("MOVE");
    return yy::parser::token_type::MOVE;
}

int Lexer::processPlus(std::size_t step) {
    nextCol(step);
    print("PLUS");
    return yy::parser::token_type::PLUS;
}

int Lexer::processMinus(std::size_t step) {
    nextCol(step);
    print("MINUS");
    return yy::parser::token_type::MINUS;
}

int Lexer::processMultiplication(std::size_t step) {
    nextCol(step);
    print("MULTIPLICATION");
    return yy::parser::token_type::MULTIPLICATION;
}

int Lexer::processDivision(std::size_t step) {
    nextCol(step);
    print("DIVISION");
    return yy::parser::token_type::DIVISION;
}

int Lexer::processAssignment(std::size_t step) {
    nextCol(step);
    print("ASSIGNMENT");
    return yy::parser::token_type::ASSIGNMENT;
}

int Lexer::processLess(std::size_t step) {
    nextCol(step);
    print("LESS");
    return yy::parser::token_type::LESS;
}

int Lexer::processGreater(std::size_t step) {
    nextCol(step);
    print("GREATER");
    return yy::parser::token_type::GREATER;
}

int Lexer::processRemainder(std::size_t step) {
    nextCol(step);
    print("REMAINDER");
    return yy::parser::token_type::REMAINDER;
}

int Lexer::processPlusAssingment(std::size_t step) {
    nextCol(step);
    print("PLUS_ASSIGNMENT");
    return yy::parser::token_type::PLUS_ASSIGNMENT;
}

int Lexer::processMinusAssingment(std::size_t step) {
    nextCol(step);
    print("MINUS_ASSIGNMENT");
    return yy::parser::token_type::MINUS_ASSIGNMENT;
}

int Lexer::processMultiplicationAssingment(std::size_t step) {
    nextCol(step);
    print("MULTIPLICATION_ASSIGNMENT");
    return yy::parser::token_type::MULTIPLICATION_ASSIGNMENT;
}

int Lexer::processDivisionAssingment(std::size_t step) {
    nextCol(step);
    print("DIVISION_ASSIGNMENT");
    return yy::parser::token_type::DIVISION_ASSIGNMENT;
}

int Lexer::processRemainderAssingment(std::size_t step) {
    nextCol(step);
    print("REMAINDER_ASSIGNMENT");
    return yy::parser::token_type::REMAINDER_ASSIGNMENT;
}

int Lexer::processLessEqual(std::size_t step) {
    nextCol(step);
    print("LESS_ASSIGNMENT");
    return yy::parser::token_type::LESS_EQUAL;
}

int Lexer::processGreaterEqual(std::size_t step) {
    nextCol(step);
    print("GREATER_ASSIGNMENT");
    return yy::parser::token_type::GREATER_EQUAL;
}

int Lexer::processEqual(std::size_t step) {
    nextCol(step);
    print("EQUAL");
    return yy::parser::token_type::EQUAL;
}

int Lexer::processNotEqual(std::size_t step) {
    nextCol(step);
    print("NOT_EQUAL");
    return yy::parser::token_type::NOT_EQUAL;
}

int Lexer::processLogicalNot(std::size_t step) {
    nextCol(step);
    print("LOGICAL_NOT");
    return yy::parser::token_type::LOGICAL_NOT;
}

int Lexer::processLogicalOr(std::size_t step) {
    nextCol(step);
    print("LOGICAL_OR");
    return yy::parser::token_type::LOGICAL_OR;
}

int Lexer::processLogicalAnd(std::size_t step) {
    nextCol(step);
    print("LOGICAL_AND");
    return yy::parser::token_type::LOGICAL_AND;
}

int Lexer::processBitwiseNot(std::size_t step) {
    nextCol(step);
    print("BITWISE_NOT");
    return yy::parser::token_type::BITWISE_NOT;
}

int Lexer::processBitwiseAnd(std::size_t step) {
    nextCol(step);
    print("BITWISE_AND");
    return yy::parser::token_type::BITWISE_AND;
}

int Lexer::processBitwiseOr(std::size_t step) {
    nextCol(step);
    print("BITWISE_OR");
    return yy::parser::token_type::BITWISE_OR;
}

int Lexer::processBitwiseXor(std::size_t step) {
    nextCol(step);
    print("BITWISE_XOR");
    return yy::parser::token_type::BITWISE_XOR;
}

int Lexer::processBitwiseLeft(std::size_t step) {
    nextCol(step);
    print("BITWISE_LEFT");
    return yy::parser::token_type::BITWISE_LEFT;
}

int Lexer::processBitwiseRight(std::size_t step) {
    nextCol(step);
    print("BITWISE_RIGHT");
    return yy::parser::token_type::BITWISE_RIGHT;
}

int Lexer::processBitwiseAndAssingment(std::size_t step) {
    nextCol(step);
    print("BITWISE_AND_ASSIGNMENT");
    return yy::parser::token_type::BITWISE_AND_ASSIGNMENT;
}

int Lexer::processBitwiseOrAssingment(std::size_t step) {
    nextCol(step);
    print("BITWISE_OR_ASSIGNMENT");
    return yy::parser::token_type::BITWISE_OR_ASSIGNMENT;
}

int Lexer::processBitwiseXorAssingment(std::size_t step) {
    nextCol(step);
    print("BITWISE_XOR_ASSIGNMENT");
    return yy::parser::token_type::BITWISE_XOR_ASSIGNMENT;
}

int Lexer::processBitwiseLeftAssingment(std::size_t step) {
    nextCol(step);
    print("BITWISE_LEFT_ASSIGNMENT");
    return yy::parser::token_type::BITWISE_LEFT_ASSIGNMENT;
}

int Lexer::processBitwiseRightAssingment(std::size_t step) {
    nextCol(step);
    print("BITWISE_RIGHT_ASSIGNMENT");
    return yy::parser::token_type::BITWISE_RIGHT_ASSIGNMENT;
}

int Lexer::processIncrement(std::size_t step) {
    nextCol(step);
    print("INCREMENT");
    return yy::parser::token_type::INCREMENT;
}

int Lexer::processDecrement(std::size_t step) {
    nextCol(step);
    print("DECREMENT");
    return yy::parser::token_type::DECREMENT;
}

int Lexer::processLP(std::size_t step) {
    nextCol(step);
    print("LP");
    return yy::parser::token_type::LP;
}

int Lexer::processRP(std::size_t step) {
    nextCol(step);
    print("RP");
    return yy::parser::token_type::RP;
}

int Lexer::processLB(std::size_t step) {
    nextCol(step);
    print("LB");
    return yy::parser::token_type::LB;
}

int Lexer::processRB(std::size_t step) {
    nextCol(step);
    print("RB");
    return yy::parser::token_type::RB;
}

int Lexer::processLS(std::size_t step) {
    nextCol(step);
    print("LS");
    return yy::parser::token_type::LS;
}

int Lexer::processRS(std::size_t step) {
    nextCol(step);
    print("RS");
    return yy::parser::token_type::RS;
}

int Lexer::processComma(std::size_t step) {
    nextCol(step);
    print("COMMA");
    return yy::parser::token_type::COMMA;
}

int Lexer::processScolon(std::size_t step) {
    nextCol(step);
    print("SCOLON");
    return yy::parser::token_type::SCOLON;
}

int Lexer::processDot(std::size_t step) {
    nextCol(step);
    print("DOT");
    return yy::parser::token_type::DOT;
}

int Lexer::processName(std::size_t step) {
    nextCol(step);
    print("NAME");
    return yy::parser::token_type::NAME;
}

#endif

Lexer::Lexer(std::istream& is) : yyFlexLexer(is, std::cout) {}
