//
// Created by Jesse Woods on 10/7/26.
//
#include "parser/parser.h"

#include "lexer/token_stream/token_stream.h"
#include "parser/parser_function_names.h"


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
        fprintf(stderr, "Error: attempt to parse a NULL token stream.\n");
        return false;
    }
    if (position == nullptr) {
        fprintf(stderr, "Error: attempt to parse a NULL position.\n");
        return false;
    }
    if(*position >= stream->size){
        fprintf(stderr, "Error: position value out of bounds for TokenStream size.\n");
        return false;
    }
    return true;
}
/*-------------------------------------------------------------------------------
 * type-specifier = 'void' | 'char' | 'short' | 'int' | 'long' | 'float' | 'double'
 *                | 'signed' | 'unsigned' | '_Bool' | '_Complex' | '_Imaginary'
 *                | struct-or-union-specifier | enum-specifier | typedef-name;
 * Current implementation only recognizes first 9 types.
 * TODO implement 6 other types
 * -----------------------------------------------------------------------------*/
static bool is_type_specifier(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if(token_at(stream, *position)->type != KEYWORD) {
        return false;
    }
    static const char* type_specifiers[9] = {
        "char", "double", "float", "int", "long", "short", "signed", "unsigned", "void"
    };
    for (int i = 0; i < 9; i++) {
        if (compare_string_slice_to_c_string(token_at(stream, *position)->slice, type_specifiers[i])) {
            (*position)++;
            return true;
        }
    }
    return false;
}
 /*-------------------------------------------------------------------------------
 * storage-class-specifier = 'typedef' | 'extern' | 'static' | 'auto' | 'register'
 * -----------------------------------------------------------------------------*/
static bool is_storage_class_specifier(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if(token_at(stream, *position)->type != KEYWORD){ return false;}
    static const char* storage_class_specifiers[5] = {
        "auto", "register", "static", "extern", "typedef"
    };

    for (int i = 0; i < 5; i++) {
        if (compare_string_slice_to_c_string(token_at(stream, *position)->slice, storage_class_specifiers[i])) {
            (*position)++;
            return true;
        }
    }
    return false;
}
static bool is_signed_or_unsigned(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if (compare_string_slice_to_c_string(token_at(stream, *position)->slice, "signed")
        || compare_string_slice_to_c_string(token_at(stream, *position)->slice, "unsigned")) {
        (*position)++;
        return true;
    }
    return false;
}
/*---------------------------------------------------------------------------------
 * type-qualifier = 'const' | 'restrict' | 'volatile'
 * -------------------------------------------------------------*/
static bool is_type_qualifier(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if (token_at(stream, *position)->type != KEYWORD){ return false; }
    if(compare_string_slice_to_c_string(token_at(stream, *position)->slice, "volatile")|| compare_string_slice_to_c_string(token_at(stream, *position)->slice, "const")|| compare_string_slice_to_c_string(token_at(stream, *position)->slice, "restrict")) {
        (*position)++;
        return true;
    }
    return false;
}
static bool is_struct_or_union(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if (token_at(stream, *position)->type != KEYWORD) { return false; }
    if (compare_string_slice_to_c_string(token_at(stream, *position)->slice, "struct")
        || compare_string_slice_to_c_string(token_at(stream, *position)->slice, "union")) {
        (*position)++;
        return true;
    }
    return false;
}
static bool is_short_or_long(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if (token_at(stream, *position)->type != KEYWORD) { return false; }
    if (compare_string_slice_to_c_string(token_at(stream, *position)->slice, "short")
        || compare_string_slice_to_c_string(token_at(stream, *position)->slice, "long")) {
        (*position)++;
        return true;
    }
    return false;
}
/*------------------------------------------------------------------------------------
 * declaration-specifier = storage-class-specifier | type-specifier
 *                       | type-qualifier | function-specifier;
 * Current implementation does not recognize function-specifier
 * TODO implement function-specifier recognition
 *----------------------------------------------------------------------------------*/
static bool is_declaration_specifier(const TokenStream * stream, size_t * position) {

    return is_storage_class_specifier(stream, position) || is_type_specifier(stream, position) || is_type_qualifier(stream, position);
}
/*----------------------------------------------------------------
 * Current implementation only returns true if token is
 * of type IDENTIFIER
 * TODO implement <declarator> ::= {<pointer>}? <direct-declarator>
 * -------------------------------------------------------------*/
static bool is_declarator(const TokenStream * stream, size_t * position) {

    if(!is_valid_input(stream, position)){ return false; }

    if (token_at(stream, *position)->type == IDENTIFIER) {
        (*position)++;
        return true;
    }
    return false;
}
/*---------------------------------------------------------------------------------
 * specifier-qualifier = type-specifier | type-qualifier;
 * -------------------------------------------------------------------------------*/
static bool is_specifier_qualifier(const TokenStream * stream, size_t * position) {

    return is_type_specifier(stream, position) || is_type_qualifier(stream, position);

}
static bool is_function_specifier(const TokenStream * stream, size_t * position){

    if(!is_valid_input(stream, position)){ return false; }

    if (token_at(stream, *position)->type == KEYWORD && compare_string_slice_to_c_string(token_at(stream, *position)->slice, "inline")) {
        (*position)++;
        return true;
    }
    return false;
}
static bool is_one_specifier_declaration(const TokenStream *stream, size_t *position) {

    if(!is_valid_input(stream, position)){ return false; }

    //Function logic
    size_t temporary_position = *position;

    if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void")) { return false; }

    if (is_type_specifier(stream, &temporary_position)){
        if (temporary_position >= stream->size) { return false; }

        if (token_at(stream, temporary_position)->type == IDENTIFIER){
            *position = temporary_position + 1;
            return true;
        }
    }
    return false;
}
static bool is_two_specifier_declaration(const TokenStream *stream, size_t *position) {
    //Memory guards
    if(!is_valid_input(stream, position) || stream->size - * position < 3){ return false; }

    //Function logic
    size_t temporary_position = *position;

    if (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void") || compare_string_slice_to_c_string(token_at(stream, temporary_position + 1)->slice, "void")) { return false; }
    if (token_at(stream, temporary_position)->type == KEYWORD && token_at(stream, temporary_position + 1)->type == KEYWORD && token_at(stream, temporary_position + 2)->type == IDENTIFIER) {
        //reject signed signed, unsigned unsigned, signed, unsigned, and unsigned signed
        if (is_signed_or_unsigned(stream, &temporary_position) && is_signed_or_unsigned(stream, &temporary_position)) { return false; }
        temporary_position = *position;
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
        if (is_type_specifier(stream, &temporary_position) && is_type_qualifier(stream, &temporary_position)){
            *position = temporary_position + 1;
            return true;
        }
        temporary_position = *position;
        if(is_type_qualifier(stream, &temporary_position) && is_type_specifier(stream, &temporary_position)){
            *position = temporary_position + 1;
            return true;
        }
        temporary_position = *position;
        if(is_signed_or_unsigned(stream, &temporary_position) && is_type_specifier(stream, &temporary_position)){
            *position = temporary_position + 1;
            return true;
        }
        temporary_position = *position;
        if(is_type_specifier(stream, &temporary_position) && is_signed_or_unsigned(stream, &temporary_position)){
            *position = temporary_position + 1;
            return true;
        }
        temporary_position = *position;
        if(is_short_or_long(stream, &temporary_position) && is_type_specifier(stream, &temporary_position)){
            *position = temporary_position + 1;
            return true;
        }
        temporary_position = *position;
        if(is_type_specifier(stream, &temporary_position) && is_short_or_long(stream, &temporary_position)) {
            *position = temporary_position + 1;
            return true;
        }
        temporary_position = *position;
    }

    return false;
}
static bool is_declaration_specifier_sequence(const TokenStream *stream, size_t *position) {

    return is_two_specifier_declaration(stream, position) || is_one_specifier_declaration(stream, position);

}
static bool is_parameter(const TokenStream *stream , size_t *position) {

    //Memory guards
    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    //Function logic
    if (is_declaration_specifier_sequence(stream, &temporary_position)) {
        if (temporary_position < stream->size) {
            if (token_at(stream, temporary_position)->type == R_PARENTHESES || token_at(stream, temporary_position)->type == COMMA) {
                *position = temporary_position;
                return true;
            }
        }
    }
    return false;
}

static bool is_parameter_list(const TokenStream* stream, size_t * position) {

    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;

    if (token_at(stream, temporary_position)->type != L_PARENTHESES) { return false; }
    temporary_position++;
    if (temporary_position >= stream->size) { return false; }
    if (token_at(stream, temporary_position)->type == R_PARENTHESES){
        *position = temporary_position + 1;
        return true;
    }
    if (stream->size - temporary_position >= 2 &&
        compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void") &&
            token_at(stream, temporary_position + 1)->type == R_PARENTHESES) {

        *position = temporary_position + 2;
        return true;
    }
    while (is_parameter(stream, &temporary_position)) {

        if (token_at(stream, temporary_position)->type == R_PARENTHESES){
            *position = temporary_position + 1;
            return true;

        }

        temporary_position++;
    }

    return false;
}
/*------------------------------------------------------------------------------
 * function-header = declaration-specifiers, declarator, [declaration-list]
 * Current implementation requires specifiers/qualifiers in this order.        *
 * For example, "volatile int a()" is accepted, but "int volatile a()" is not.
 *
 * TODO: Support flexible ordering of declaration specifiers and qualifiers.
 * ---------------------------------------------------------------------------*/
static bool is_function_header(const TokenStream *stream , size_t *position) {

    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;

    //Handle inline and/or extern|static

    if(is_function_specifier(stream, &temporary_position)){
        if((is_valid_input(stream, &temporary_position) && token_at(stream, temporary_position)->type == KEYWORD) && (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "extern")
            || compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "static"))){
              temporary_position++;
        }
    }
    else if((is_valid_input(stream, &temporary_position) && token_at(stream, temporary_position)->type == KEYWORD) && (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "extern")
        || compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "static"))){
            temporary_position++;
            is_function_specifier(stream, &temporary_position);
        }
    if((is_valid_input(stream, &temporary_position) && token_at(stream, temporary_position)->type == KEYWORD) && (compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "void"))){
        temporary_position++;
        if(is_declarator(stream, &temporary_position)){
            if(is_parameter_list(stream, &temporary_position)){
                *position = temporary_position;
                return true;
            }
            return false;
        }
        return false;
    }
    else if(is_declaration_specifier_sequence(stream, &temporary_position) && is_parameter_list(stream, &temporary_position)){
        *position = temporary_position;
        return true;
    }
    return false;
}

/*------------------------------------------------------------------------------
 *
 * function-declaration = function-header ";"
 *
 * ---------------------------------------------------------------------------*/
static bool is_function_declaration(const TokenStream * stream, size_t * position){
    if(!is_valid_input(stream, position)){ return false; }
    size_t temporary_position = *position;
    if((is_function_header(stream, &temporary_position)) && (temporary_position < stream->size) && token_at(stream, temporary_position)->type == SEMICOLON){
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
static bool is_expression(const TokenStream * stream, size_t * position){

    if (!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;

    if((stream->size - temporary_position >= 1) && token_at(stream, temporary_position)->type == INTEGER){
        *position = temporary_position + 1;
        return true;
    }
    return false;
}
/*--------------------------------------------------------------------------------------
 * jump-statement = 'goto', identifier, ';' | 'continue', ';' | 'break', ';' | 'return', [expression], ';';
 *
 * Currently handles 'continue', 'break', and 'return' type statements.
 * TODO implement functionality for 'goto' keyword
 *
 * ------------------------------------------------------------------------------------*/
static bool is_jump_statement(const TokenStream * stream, size_t * position){

    if(!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    if(temporary_position < stream->size && token_at(stream, temporary_position)->type == KEYWORD){
        if(compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "continue") || compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "break") || compare_string_slice_to_c_string(token_at(stream, temporary_position)->slice, "return")){
            temporary_position++;
            if(compare_string_slice_to_c_string(token_at(stream, temporary_position - 1)->slice, "return")){
                is_expression(stream, &temporary_position);
            }
            if(temporary_position < stream->size && token_at(stream, temporary_position)->type == SEMICOLON){
                *position = temporary_position + 1;
                return true;
            }
        }
    }

    return false;
}
/*--------------------------------------------------------------------------------------
 * statement = labeled-statement
 *           | compound-statem*ent
 *           | expression-statement
 *           | selection-statement
 *           | iteration-statement
 *           | jump-statement;
 *
 * Currently is a palceholder, returning value for jump statement only.
 * TODO implement functionality for all but jump-statement.
 *
 * ------------------------------------------------------------------------------------*/
static bool is_statement(const TokenStream * stream, size_t * position){

    if(!is_valid_input(stream, position)){ return false; }
    size_t temporary_position = *position;
    if(is_jump_statement(stream, &temporary_position)){
        *position = temporary_position;
        return true;
    }
    return false;
}
/*---------------------------------------------------------------------------------------
 * declaration = declaration-specifiers, [init-declarator-list], ';';
 *
 * Currently is a placeholder, returning only true;
 * TODO implement declaration recognition
 *
 * ----------------------------------------------------------------------------------*/
static bool is_declaration(const TokenStream * stream, size_t * position){
    if(!is_valid_input(stream, position)){ return false; }
    return false;
}
/*--------------------------------------------------------------------------------------
 * compound-statement = '{', {declaration-or-statement}, '}';
 * ------------------------------------------------------------------------------------*/
static bool is_compound_statement(const TokenStream * stream, size_t * position){

    if(!is_valid_input(stream, position)){ return false; }

    size_t temporary_position = *position;
    if(is_valid_input(stream, &temporary_position) && token_at(stream, temporary_position)->type == L_BRACE){
        temporary_position++;
        do{
            if(is_valid_input(stream, &temporary_position) && token_at(stream, temporary_position)->type == R_BRACE){
                *position = temporary_position + 1;
                return true;
            }
        }while(is_declaration(stream, &temporary_position) || is_statement(stream, &temporary_position));
    }

    return false;
}
static bool is_function_definition(const TokenStream * stream, size_t * position){

    if (!is_valid_input(stream, position)) { return false; }

    size_t temporary_position = *position;

    if (is_function_header(stream, &temporary_position) && is_compound_statement(stream, &temporary_position)) {
        *position = temporary_position;
        return true;
    }

    return false;
}
bool test_parse_function(const TokenStream *stream, const enum PARSER_FUNCTION_NAME function_name, const bool expected_result, size_t expected_position) {
    if (function_name == IS_PARAMETER) {
        size_t position = 0;
        const bool function_return_value = is_parameter(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            print_stream(stream);
            printf("\nExpected result: %d Actual result: %d Expected position: %zu Actual position: %zu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_PARAMETER_LIST) {
        size_t position = 0;
        const bool function_return_value = is_parameter_list(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            printf("Expected result: %d Actual result: %d Expected position: %zu Actual position: %zu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_FUNCTION_HEADER) {
        size_t position = 0;
        const bool function_return_value = is_function_header(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            printf("Expected result: %d Actual result: %d Expected position: %zu Actual position: %zu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_FUNCTION_DECLARATION) {
        size_t position = 0;
        const bool function_return_value = is_function_declaration(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            printf("Expected result: %d Actual result: %d Expected position: %zu Actual position: %zu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_JUMP_STATEMENT) {
        size_t position = 0;
        const bool function_return_value = is_jump_statement(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            printf("Expected result: %d Actual result: %d Expected position: %zu Actual position: %zu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    if (function_name == IS_FUNCTION_DEFINITION) {
        size_t position = 0;
        const bool function_return_value = is_function_definition(stream, &position);
        if (function_return_value != expected_result || position != expected_position) {
            printf("Test failed.\n");
            print_stream(stream);
            printf("\nExpected result: %d Actual result: %d Expected position: %zu Actual position: %zu\n", expected_result, function_return_value, expected_position, position);
            return false;
        }
    }
    return true;
}

