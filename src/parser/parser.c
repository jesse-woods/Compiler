//
// Created by Jesse Woods on 10/7/26.
//
#include "parser/parser.h"

#include "lexer/token_stream/token_stream.h"
#include "parser/parser_function_names.h"

/*-----------------------------------------------------------------
 * parser.c
 *
 * Naming conventions:
 *
 * is_*()       Examines a single token and returns a boolean.
 *
 * is_valid_*() Analyzes a sequence of tokens against C syntax rules.
 *              Returns true and advances position on success.
 *              Returns false and leaves position unchanged on failure.
 *
 * ---------------------------------------------------------------*/

static bool is_type_specifier(const Token * token) {

    if (token == nullptr || token->slice == nullptr) {
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (token->type != KEYWORD) {
        return false;
    }
    static const char* type_specifiers[9] = {
        "char", "double", "float", "int", "long", "short", "signed", "unsigned", "void"
    };
    for (int i = 0; i < 9; i++) {
        if (compare_string_slice_to_c_string(token->slice, type_specifiers[i])) {
            return true;
        }
    }
    return false;
}
 /*---------------------------------------------------------------
 * Currently returns true only for keywords "static".
 * TODO: Support "auto", "register", "extern" and "typedef" as well,
 *  when they become valid prefixes.
 * -------------------------------------------------------------*/
static bool is_storage_class_specifier(const Token * token) {
    if (token == nullptr || token->slice == nullptr) {
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (token->type == KEYWORD && compare_string_slice_to_c_string(token->slice, "static")) {
        return true;
    }
    //static const char* storage_class_specifiers[5] = {
    //    "auto", "register", "static", "extern", "typedef"
    //};
    //for (int i = 0; i < 5; i++) {
    //    if (compare_string_slice_to_c_string(token->slice, storage_class_specifiers[i])) {
    //        return true;
    //    }
    //}
    return false;
}
static bool is_signed_or_unsigned(const Token * token) {
    if (token == nullptr || token->slice == nullptr){
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (compare_string_slice_to_c_string(token->slice, "signed") || compare_string_slice_to_c_string(token->slice, "unsigned")) {
        return true;
    }
    return false;
}
/*----------------------------------------------------------------
 * Currently returns true only for keyword "volatile".
 * TODO: Support "const" as well, when it becomes a valid prefix
 * -------------------------------------------------------------*/
static bool is_type_qualifier(const Token * token) {
    if (token == nullptr || token->slice == nullptr) {
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (token->type == KEYWORD && compare_string_slice_to_c_string(token->slice, "volatile")) {
        return true;
    }
    return false;
}
static bool is_struct_or_union(const Token * token) {
    if (token == nullptr || token->slice == nullptr){
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (token->type != KEYWORD) {
        return false;
    }
    if (compare_string_slice_to_c_string(token->slice, "struct") || compare_string_slice_to_c_string(token->slice, "union")) {
        return true;
    }
    return false;
}
static bool is_short_or_long(const Token * token) {
    if (token == nullptr || token->slice == nullptr){
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (token->type != KEYWORD) {
        return false;
    }
    if (compare_string_slice_to_c_string(token->slice, "short") || compare_string_slice_to_c_string(token->slice, "long")) {
        return true;
    }
    return false;
}
static bool is_declaration_specifier(const Token * token) {
    if (token == nullptr || token->slice == nullptr) {
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (is_storage_class_specifier(token) || is_type_specifier(token) || is_type_qualifier(token)) {
        return true;
    }
    return false;
}
/*----------------------------------------------------------------
 * Current implementation only returns true if token is
 * of type IDENTIFIER
 * TODO implement <declarator> ::= {<pointer>}? <direct-declarator>
 * -------------------------------------------------------------*/
static bool is_declarator(const Token * token) {
    if (token == nullptr || token->slice == nullptr) {
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (token->type == IDENTIFIER) {
        return true;
    }
    return false;
}
static bool is_specifier_qualifier(const Token * token) {
    if (token == nullptr || token->slice == nullptr) {
        printf("Error: attempt to parse a NULL token.\n");
        return false;
    }
    if (is_type_specifier(token) || is_type_qualifier(token)) {
        return true;
    }
    return false;
}
/*---------------------------------------------------------------
 * Parser recognition functions
 * All recognition functions that take a TokenStream* and a size_t*
 * follow the same cursor contract:
 * SUCCESS:
 *   Return true. *position will be advanced to the Token*
 *   immediately following recognized grammatical structure
 * FAILURE:
 *   Return false and leave *position unchanged.
 *
 * Position is updated only upon success.
 *---------------------------------------------------------------*/

//This function is exception as it acts as memory guards for subsequent functions.
static bool is_valid_input(const TokenStream * stream, const size_t * position){

    if (stream == nullptr || stream->tokens == nullptr) {
        printf("Error: attempt to parse a NULL token stream.\n");
        return false;
    }
    if (position == nullptr) {
        printf("Error: attempt to parse a NULL position.\n");
        return false;
    }
    if(*position > stream->size){
        printf("Error: position value out of bounds for TokenStream size.\n");
        return false;
    }
    return true;
}
static bool is_valid_one_specifier_declaration(const TokenStream *stream, size_t *position) {

    if(!is_valid_input(stream, position) || stream->size - *position < 2){ return false; }

    //Function logic
    const size_t temporary_position = *position;
    if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void")) { return false; }
    if (is_type_specifier(token_at(stream, temporary_position)) && token_at(stream, temporary_position + 1)->type == IDENTIFIER){
        *position+=2;
        return true;
    }
    return false;
}
static bool is_valid_two_specifier_declaration(const TokenStream *stream, size_t *position) {
    //Memory guards
    if(!is_valid_input(stream, position) || stream->size - * position < 3){ return false; }

    //Function logic
    const size_t temporary_position = *position;

    if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void") || compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "void")) { return false; }
    if (token_at(stream, temporary_position)->type == KEYWORD && token_at(stream, temporary_position + 1)->type == KEYWORD && token_at(stream, temporary_position + 2)->type == IDENTIFIER) {
        //reject signed signed, unsigned unsigned, signed, unsigned, and unsigned signed
        if (is_signed_or_unsigned(token_at(stream, temporary_position)) && is_signed_or_unsigned(token_at(stream, temporary_position + 1))) { return false; }
        // reject short float, short double, long float, and short long
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"short") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "float")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"short") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "double")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"long") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "float")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"short") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "long")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"long") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "short")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"float") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "short")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"float") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "long")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"double") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "short")) { return false;}


        //reject signed double, unsigned double, signed float, unsigned float
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"signed") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "float")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"signed") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "double")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"unsigned") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "float")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"unsigned") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "double")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"float") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "signed")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"float") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "unsigned")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"double") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "signed")) { return false;}
        if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice,"double") && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "unsigned")) { return false;}


        //Handle general case
        if ((is_type_specifier(token_at(stream, temporary_position)) && is_type_qualifier(token_at(stream, temporary_position + 1)))||
            (is_type_qualifier(token_at(stream, temporary_position)) && is_type_specifier(token_at(stream, temporary_position + 1)))||
            (is_signed_or_unsigned(token_at(stream, temporary_position)) && is_type_specifier(token_at(stream, temporary_position + 1)))||
            (is_type_specifier(token_at(stream, temporary_position)) && is_signed_or_unsigned(token_at(stream, temporary_position + 1)))||
            (is_short_or_long(token_at(stream, temporary_position)) && is_type_specifier(token_at(stream, temporary_position + 1)))||
            (is_type_specifier(token_at(stream, temporary_position)) && is_short_or_long(token_at(stream, temporary_position + 1)))) {
            *position+=3;
            return true;
            }
    }
    return false;
}
static bool is_valid_declaration_specifier_sequence(const TokenStream *stream, size_t *position) {

    return is_valid_two_specifier_declaration(stream, position) || is_valid_one_specifier_declaration(stream, position);

}
static bool is_valid_parameter(const TokenStream *stream , size_t *position) {

    //Memory guards
    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    //Function logic
    if (is_valid_declaration_specifier_sequence(stream, &temporary_position)) {
        if (temporary_position < stream->size) {
            if (temporary_position == 1 && token_at(stream, temporary_position)->type != R_PARENTHESES) { return false; }
            if (token_at(stream, temporary_position)->type == R_PARENTHESES || token_at(stream, temporary_position)->type == COMMA) {
                *position = temporary_position;
                return true;
            }
        }
    }
    return false;
}

static bool is_valid_parameter_list(const TokenStream* stream, size_t * position) {

    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    if (token_at(stream, temporary_position)->type != L_PARENTHESES) { return false; }
    if (temporary_position + 1 >= stream->size) { return false; }
    if (token_at(stream, temporary_position + 1)->type == R_PARENTHESES) {
        *position+=2;
        return true;
    }
    if (temporary_position + 2 <= stream->size && compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "void") && token_at(stream, temporary_position + 2)->type == R_PARENTHESES) {
        *position += 3;
        return true;
    }
    if (temporary_position + 1 < stream->size) {
        temporary_position++;
    }
    while (is_valid_parameter(stream, &temporary_position)){
        temporary_position++;
        if (token_at(stream, temporary_position - 1)->type == R_PARENTHESES){
            *position = temporary_position;
            return true;
        }
    }
    return false;
}
/*------------------------------------------------------------------------------
 * <function-header> ::= {<type-qualifier> | <storage-class-specifier>}*
 *     <declaration-specifier-sequence>
 *     <identifier> "(" <parameter-list>? ")"
 * Current implementation requires specifiers/qualifiers in this order.        *
 * For example, "volatile int a()" is accepted, but "int volatile a()" is not.
 *
 * TODO: Support flexible ordering of declaration specifiers and qualifiers.
 * ---------------------------------------------------------------------------*/
static bool is_valid_function_header(const TokenStream *stream , size_t *position) {

    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;

    if((stream->size - temporary_position >= 2) &&
        ((is_type_qualifier(token_at(stream, temporary_position)) && is_storage_class_specifier(token_at(stream, temporary_position + 1))) ||
            (is_storage_class_specifier(token_at(stream, temporary_position)) && is_type_qualifier(token_at(stream, temporary_position + 1))))){
            temporary_position+=2;
    }
    else if((temporary_position < stream->size) && (is_type_qualifier(token_at(stream, temporary_position)) || is_storage_class_specifier(token_at(stream, temporary_position)))){
        temporary_position++;
    }
    //handle void as a return value as a special case
    if(stream->size - temporary_position >= 2){
        if(token_at(stream, temporary_position)->type == KEYWORD && compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void")){
            temporary_position++;
            if(token_at(stream, temporary_position)->type == IDENTIFIER){
                temporary_position++;
                if(is_valid_parameter_list(stream, &temporary_position)){
                    *position = temporary_position;
                    return true;
                }
                return false;
            }else{ return false; }
        }
    }
    if(is_valid_declaration_specifier_sequence(stream, &temporary_position) && is_valid_parameter_list(stream, &temporary_position)){
        *position = temporary_position;
        return true;
    }
    return false;
}
/*------------------------------------------------------------------------------
 *
 * <function-declaration> ::= <function-header>";"
 *
 * ---------------------------------------------------------------------------*/
static bool is_valid_function_declaration(const TokenStream * stream, size_t * position){
    if(!is_valid_input(stream, position)){ return false; }
    size_t temporary_position = *position;
    if((is_valid_function_header(stream, &temporary_position)) && (temporary_position < stream->size) && token_at(stream, temporary_position)->type == SEMICOLON){
        *position = temporary_position + 1;
        return true;
    }
    return false;
}
/*-----------------------------------------------------------------------------------
 * <expression> ::= <assignment-expression> | <expression> , <assignment-expression>
 *
 * Current implementation returns true, advances pointer only if input is integer
 * TODO implement full expression parsing
 * ---------------------------------------------------------------------------------*/
static bool is_valid_expression(const TokenStream * stream, size_t * position){

    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;

    if((stream->size - temporary_position >= 1) && token_at(stream, temporary_position)->type == INTEGER){
        *position = temporary_position + 1;
        return true;
    }
    return false;
}
static bool is_valid_jump_statement(const TokenStream * stream, size_t * position){

    if(!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    if(stream->size - temporary_position >= 1 && token_at(stream, temporary_position)->type == KEYWORD){
        if(compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "continue") || compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "break") || compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "return")){
            temporary_position++;
            if(compare_string_slice_to_c_string(token_at(stream, temporary_position - 1)->slice, "return")){
                is_valid_expression(stream, &temporary_position);
            }
            if(stream->size - temporary_position >= 1 && token_at(stream, temporary_position)->type == SEMICOLON){
                *position = temporary_position + 1;
                return true;
            }
        }
    }

    return false;
}
/*
static bool is_valid_compound_statement(const TokenStream * stream, size_t * position){

    if(!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    if(stream->size - temporary_position >= 1 && token_at(stream, temporary_position)->type == L_BRACE){
        temporary_position++;
        do{
            if(stream->size - temporary_position >= 1 && token_at(stream, temporary_position)->type == R_BRACE){
                *position = temporary_position + 1;
                return true;
            }
        }while(is_valid_declaration(stream, &temporary_position) || is_valid_statement(stream, &temporary_position));
    }

    return false;
}
*/
bool test_parse_function(const TokenStream *stream, const enum PARSER_FUNCTION_NAME function_name, const bool expected_result, size_t expected_position) {
    if (function_name == IS_VALID_PARAMETER) {
        size_t position = 0;
        const bool function_return_value = is_valid_parameter(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {

            printf("Test failed.\n");
            print_stream(stream);
            printf("\nExpected result: %d Actual result: %d Expected position: %lu Actual position: %lu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_VALID_PARAMETER_LIST) {
        size_t position = 0;
        const bool function_return_value = is_valid_parameter_list(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            printf("Expected result: %d Actual result: %d Expected position: %lu Actual position: %lu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_VALID_FUNCTION_HEADER) {
        size_t position = 0;
        const bool function_return_value = is_valid_function_header(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            printf("Expected result: %d Actual result: %d Expected position: %lu Actual position: %lu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
        if (function_name == IS_VALID_FUNCTION_DECLARATION) {
            size_t position = 0;
            const bool function_return_value = is_valid_function_declaration(stream, &position);
            if (function_return_value != expected_result || position != expected_position) {
                printf("Test failed.\n");
                printf("Expected result: %d Actual result: %d Expected position: %lu Actual position: %lu\n", expected_result, function_return_value, expected_position, position);
                return false;
            }
        }
        if (function_name == IS_VALID_JUMP_STATEMENT) {
            size_t position = 0;
            const bool function_return_value = is_valid_jump_statement(stream, &position);
            if (function_return_value != expected_result || position != expected_position) {
                printf("Test failed.\n");
                printf("Expected result: %d Actual result: %d Expected position: %lu Actual position: %lu\n", expected_result, function_return_value, expected_position, position);
                return false;
            }
        }
    }
    return true;
}

