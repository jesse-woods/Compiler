#include <stdio.h>
#include <stdlib.h>
#include "../../include/lexer/token_stream/string_slice.h"
//
// Created by Jesse Woods on 9/5/26.
//
// trims a substring from a given string's start and end
// position

bool is_valid_string_slice(const string_slice * str){

    return str != nullptr && str->slice != nullptr &&  str->length != 0;

}
bool compare_string_slice_to_c_string(const string_slice* str, const char* cstr) {
    size_t i = 0;
    while (i < str->length && cstr[i] != '\0') {
        if (str->slice[i] != cstr[i]) {
            return false;
        }
        i++;
    }
    // Both must reach the end simultaneously
    return (i == str->length && cstr[i] == '\0');
}
const string_slice* slice_string(const char* sliced_string, const size_t start, const size_t length){
    if (sliced_string == nullptr || sliced_string[0] == '\0')
    {
        fprintf(stderr, "Error: Attempt to slice empty string.\n");
        return nullptr;
    }
    const auto return_slice = (string_slice*)malloc(sizeof(string_slice));

    //Protect against failed malloc
    if (return_slice == nullptr) {
        return nullptr;
    }

    return_slice->slice = sliced_string + start;
    return_slice->length =  length;
    return return_slice;
}
void print_slice(const string_slice* str)
{
    if (str == nullptr) {
        fprintf(stderr, "Error: Attempt to print empty string.\n");
        return;
    }

    for (size_t i = 0; i < str->length; i++)
        printf("%c", str->slice[i]);
    printf("\n");

}

void print_slice_to_file(FILE* file, const string_slice* str) {
    if (file == nullptr||str == nullptr || str->slice == nullptr) return;
    if(str->length > 0){ fwrite(str->slice, sizeof(char),str->length, file); }
    fputc('\n', file);
}
void free_slice(const string_slice* str) {
    if (str == nullptr) return;


    free((void*)str);

}
