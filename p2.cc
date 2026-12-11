#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor : public ExprNodeVisitor
{
    static bool isNumeric(ExprType type)
    {
        return type == ExprType::Integer ||
               type == ExprType::Float;
    }

public:
    void visit(Variable &) override {}
    void visit(IntegerConstant &) override {}
    void visit(FloatConstant &) override {}
    void visit(BooleanConstant &) override {}
    void visit(UnaryArithOp &u) override
    {
        u.getOperand().accept(*this);
        ExprType type = u.getOperand().getType();
        if (type == ExprType::Integer || type == ExprType::Float)
        {
            u.setType(type);
        }
        else
        {
            u.setType(ExprType::ErrorType);
        }
    }
    void visit(LogicalNotOp &u) override
    {
        u.getOperand().accept(*this);
        ExprType type = u.getOperand().getType();
        if (type == ExprType::Boolean)
        {
            u.setType(ExprType::Boolean);
        }
        else
        {
            u.setType(ExprType::ErrorType);
        }
    }
    void visit(BinaryArithOp &b) override
    {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType leftType = b.getLHS().getType();
        ExprType rightType = b.getRHS().getType();
        if (!isNumeric(leftType) || !isNumeric(rightType))
        {
            b.setType(ExprType::ErrorType);
        }
        else if (leftType == ExprType::Integer &&
                 rightType == ExprType::Integer)
        {
            b.setType(ExprType::Integer);
        }
        else
        {
            b.setType(ExprType::Float);
        }
    }
    void visit(EqualityOp &b) override
    {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType leftType = b.getLHS().getType();
        ExprType rightType = b.getRHS().getType();
        bool bothNumeric = isNumeric(leftType) && isNumeric(rightType);
        bool bothBoolean = leftType == ExprType::Boolean && rightType == ExprType::Boolean;
        if (bothNumeric || bothBoolean)
        {
            b.setType(ExprType::Boolean);
        }
        else
        {
            b.setType(ExprType::ErrorType);
        }
    }
    void visit(RelationalOp &b) override
    {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType leftType = b.getLHS().getType();
        ExprType rightType = b.getRHS().getType();
        if (isNumeric(leftType) && isNumeric(rightType))
        {
            b.setType(ExprType::Boolean);
        }
        else
        {
            b.setType(ExprType::ErrorType);
        }
    }
    void visit(BinaryLogicalOp &b) override
    {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType leftType = b.getLHS().getType();
        ExprType rightType = b.getRHS().getType();
        if (leftType == ExprType::Boolean && rightType == ExprType::Boolean)
        {
            b.setType(ExprType::Boolean);
        }
        else
        {
            b.setType(ExprType::ErrorType);
        }
    }
    void visit(ConditionalOp &c) override
    {
        c.getCondition().accept(*this);
        c.getExprTrue().accept(*this);
        c.getExprFalse().accept(*this);
        ExprType condType = c.getCondition().getType();
        ExprType trueType = c.getExprTrue().getType();
        ExprType falseType = c.getExprFalse().getType();
        if (condType != ExprType::Boolean ||
            trueType == ExprType::ErrorType ||
            falseType == ExprType::ErrorType)
        {
            c.setType(ExprType::ErrorType);
        }
        else if (trueType == falseType)
        {
            c.setType(trueType);
        }
        else if (isNumeric(trueType) && isNumeric(falseType))
        {
            c.setType(ExprType::Float);
        }
        else
        {
            c.setType(ExprType::ErrorType);
        }
    }
};

/// @brief Performs type checking on the expression @c expr, including all of
/// its subexpressions.
/// @param expr The expression, which is the root of the AST.
void typeCheck(Expr &expr)
{
    TypeCheckVisitor visitor;
    expr.accept(visitor);
}

#endif // EXPR_TYPE_CHECK_HPP
