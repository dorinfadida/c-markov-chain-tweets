#include "markov_chain.h"
#include <stdio.h>
#include <string.h>
//Don't change the macros!
#define FILE_PATH_ERROR "Error: incorrect file path"
#define NUM_ARGS_ERROR "Usage: invalid number of arguments"

#define DELIMITERS " \n\t\r"

#define ARGS_NUM1 5
#define ARGS_NUM2 4
#define DECIMEL_BASE 10
#define LINE_MAX 1000
#define LONGEST_TWEET 20



int fill_database (FILE *fp, int words_to_read, MarkovChain *markov_chain) {
    char line[LINE_MAX];
    int counter = 0; //count the word we read from the file.
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *word = strtok(line, DELIMITERS);
        Node *prev_node = NULL;
        while (word != NULL) {
            if (counter == words_to_read && words_to_read > 0) {
                break;
            }
            Node *current_node = add_to_database(markov_chain, word);
            if (current_node == NULL) {
                free_database(&markov_chain);
                return EXIT_FAILURE; //print and free in the function.
            }
            if (prev_node != NULL) {
                int flag = add_node_to_frequency_list(prev_node->data
                        ,current_node->data);
                if (flag == EXIT_FAILURE) {
                    free_database(&markov_chain);
                    return EXIT_FAILURE;
                }
            }
            prev_node = current_node;
            counter++;

            if (words_to_read > 0 && counter == words_to_read) {
                break;
            }
            word = strtok(NULL, DELIMITERS);
            if (check_last_word(current_node->data)==0)
            {
                prev_node=NULL;
            }
        }
    }
    return EXIT_SUCCESS;
}
int initial_markov_chain(MarkovChain *markov_chain)
{
    markov_chain->database = malloc(sizeof(LinkedList));
    if (markov_chain->database == NULL)
    {
        printf(ALLOCATION_ERROR_MESSAGE);
        free_database(&markov_chain); ////??? היה רק פרי
        return EXIT_FAILURE;
    }
    markov_chain->database->first = NULL;
    markov_chain->database->last = NULL;
    markov_chain->database->size = 0;
    return EXIT_SUCCESS;
}
int print_tweets(MarkovChain *markovchain, int tweets_num) {
    for (int i = 0; i < tweets_num; i++) {
        printf("Tweet %d: ", i + 1);
        MarkovNode *first_node = get_first_random_node
                (markovchain);
        if (first_node == NULL) {
            return EXIT_FAILURE;
        }
        generate_tweet(first_node, LONGEST_TWEET);
    }
    return EXIT_SUCCESS;
}
int main (int argc, char *argv[])
{
    if (argc!=ARGS_NUM1 && argc!=ARGS_NUM2)
    {
        printf(NUM_ARGS_ERROR);
        return EXIT_FAILURE;
    }
    const unsigned int seed = strtol(argv[1], NULL,
                                     DECIMEL_BASE);
    const int tweets_num = strtol(argv[2], NULL,
                                  DECIMEL_BASE);
    int words_num = 0;
    const char *file_path = argv[3];
    srand(seed);
    FILE *infile = fopen(file_path, "r");
    if (infile == NULL)
    {
        printf(FILE_PATH_ERROR);
        return EXIT_FAILURE;
    }
    if (argc == ARGS_NUM1) //if numbers of words to read is given
    {words_num = strtol(argv[4],NULL,DECIMEL_BASE);
    }
    MarkovChain *markovchain = malloc(sizeof(MarkovChain));
    if (markovchain == NULL)
    {printf(ALLOCATION_ERROR_MESSAGE);
        fclose(infile);
        return EXIT_FAILURE;
    }
    if(initial_markov_chain(markovchain) == 1)
    {fclose(infile);
        free_database(&markovchain);
        return EXIT_FAILURE;
    }

    if (fill_database(infile, words_num,
                      markovchain) == 1) {
        fclose(infile);
        free_database(&markovchain);
        return EXIT_FAILURE;
    }
    fclose(infile);
    int flag = print_tweets(markovchain, tweets_num);
    if (flag == 0)
    {free_database(&markovchain);
        return EXIT_SUCCESS;
    }
    free_database(&markovchain);
    return EXIT_FAILURE;
}