#include "markov_chain.h"
#include <string.h>
#include <stdlib.h>

/**
 * Get random number between 0 and max_number [0, max_number).
 * @param max_number
 * @return Random number
 */
int get_random_number(int max_number)
{
    return rand() % max_number;
}

/**
* Check if data_ptr is in database. If so, return the Node wrapping it in
 * the markov_chain, otherwise return NULL.
 * @param markov_chain the chain to look in its database
 * @param data_ptr the data to look for
 * @return Pointer to the Node wrapping given data, NULL if state not in
 * database.
 */
Node* get_node_from_database(MarkovChain *markov_chain, char *data_ptr)
{
    if (markov_chain == NULL || data_ptr == NULL)
    {
        return NULL;
    }
    Node *curr_node = markov_chain->database->first;
    while(curr_node!=NULL)
    {
        if (curr_node->data->data!=NULL)
        {
            if (strcmp(curr_node->data->data,data_ptr) == 0)
            {
                return curr_node;
            }
        }
        curr_node = curr_node->next;
    }
    return NULL;
}

/**
* If data_ptr in markov_chain, return it's node. Otherwise, create new
 * node, add to end of markov_chain's database and return it.
 * @param markov_chain the chain to look in its database
 * @param data_ptr the data to look for
 * @return Node wrapping given data_ptr in given chain's database,
 * returns NULL in case of memory allocation failure.
 */
Node* add_to_database(MarkovChain *markov_chain, char *data_ptr)
{
    Node *node_data = get_node_from_database(markov_chain,data_ptr);
    if (node_data!=NULL)
    {
        return node_data;
    }
//    Node *new_node = malloc(sizeof(Node));
//    if (new_node==NULL)  //in case of allocation fail.
//    {
//        printf(ALLOCATION_ERROR_MESSAGE);
//        return NULL;
//    }
    MarkovNode *new_markov = malloc(sizeof (MarkovNode));
    if (new_markov==NULL)  //in case of allocation fail.
    {
//        free(new_node);
        printf(ALLOCATION_ERROR_MESSAGE);
        return NULL;
    }
    new_markov->data = malloc(strlen(data_ptr)+1);
    if (new_markov->data == NULL)  //in case of allocation fail.
        {
            free(new_markov);
//            free(new_node);
            printf(ALLOCATION_ERROR_MESSAGE);
            return NULL;
        }

    strcpy(new_markov->data, data_ptr);
    new_markov->frequency_list = NULL;
    new_markov->counter_list_freq = 0;
    if (add(markov_chain->database, new_markov)==1)
    {
        free(new_markov->data);
        free(new_markov);
//        free(new_node);
        printf(ALLOCATION_ERROR_MESSAGE);
        return NULL;
    }
//    free(new_node);
    return markov_chain->database->last;
}


/**
 * Add the second markov_node to the frequency list of the first markov_node.
 * If already in list, update it's occurrence frequency value.
 * @param first_node
 * @param second_node
 * @return success/failure: 0 if the process was successful, 1 if in
 * case of allocation error.
 */
int add_node_to_frequency_list(MarkovNode *first_node,
                               MarkovNode *second_node)
{
    if (second_node == NULL)
    {
        return EXIT_SUCCESS;
    }
    for (int i = 0;i<first_node->counter_list_freq; i++) // check if exist
    {
        if (strcmp(first_node->frequency_list[i].
        markov_node->data,second_node->data)== 0)
        {
            first_node->frequency_list[i].frequency++;
            return EXIT_SUCCESS;
        }
    }

    MarkovNodeFrequency *new_list = realloc(
            first_node->frequency_list,
            (first_node->counter_list_freq + 1) *
            sizeof(MarkovNodeFrequency));
    if (new_list == NULL) {
        printf(ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }

    first_node->frequency_list = new_list;
    first_node->frequency_list[first_node->counter_list_freq].markov_node =
            second_node;
    first_node->frequency_list[first_node->counter_list_freq].frequency = 1;
    first_node->counter_list_freq++;
    return EXIT_SUCCESS;
}

/**
 * Free markov_chain and all of it's content from memory
 * @param markov_chain markov_chain to free
 */
void free_database(MarkovChain ** ptr_chain)
{
    if (*ptr_chain == NULL || (*ptr_chain)->database == NULL)
    {
        return;
    }
    Node *current = (*ptr_chain)->database->first;
    while (current!=NULL) {
        Node *temp = current;
        current = current->next;
        if (temp->data != NULL) {
            if (temp->data->frequency_list != NULL) {
                free(temp->data->frequency_list);
            }
            if (temp->data->data != NULL) {
                free(temp->data->data);
            }
            free(temp->data);
        }
        temp->next = NULL;
        free(temp);
    }
    (*ptr_chain)->database->first = NULL;
    (*ptr_chain)->database->last = NULL;
    free((*ptr_chain)->database);
    free((*ptr_chain));
}

/**
 * Get one random MarkovNode from the given markov_chain's database.
 * @param markov_chain
 * @return the random MarkovNode
 */
MarkovNode* get_first_random_node(MarkovChain *markov_chain)
{
    if (markov_chain == NULL ||markov_chain->database == NULL
    || markov_chain->database->size == 0)
    {
        return NULL;
    }

    while (1)
    {
        int random_num = get_random_number
                (markov_chain->database->size);
        Node *rand_node = markov_chain->database->first;
        for (int i= 0; i<random_num;i++)
        {
            if (rand_node == NULL) //if empty
            {
                return NULL;
            }
            rand_node = rand_node->next;
        }
        unsigned int len_word = strlen(rand_node->data->data);
        if(rand_node->data->data[len_word - 1]!='.')
        {
            return rand_node->data;
        }

    }

}
int get_sum_freq(MarkovNode *cur_markov_node)
// calculate the sum of amount of words after the current node and return it.
{
    int sum =  0;
    if (cur_markov_node->counter_list_freq == 0)
    {
        return sum;
    }
    for (int i=0;i<cur_markov_node->counter_list_freq;i++)
    {
        sum = sum + cur_markov_node->frequency_list[i].frequency;
    }
    return sum;
}

/**
 * Choose randomly the next MarkovNode, depend on it's occurrence frequency.
 * @param cur_markov_node current MarkovNode
 * @return the next random MarkovNode
 */
MarkovNode* get_next_random_node(MarkovNode *cur_markov_node)
{
    int sum_freq = get_sum_freq(cur_markov_node);
    if (sum_freq == 0)
    {
        return NULL;
    }
    int random_num = get_random_number(sum_freq);
    int sum = -1;
    for (int i = 0; i<=cur_markov_node->counter_list_freq;i++)
    {
        sum = sum+ cur_markov_node->frequency_list[i].frequency;
        if (sum>= random_num)
        {
            return cur_markov_node->frequency_list[i].markov_node;
        }

    }
    return NULL;
}


int check_last_word(MarkovNode *markovnode) //return 0 if its last word.
{
    if (markovnode ==NULL)
    {
        return EXIT_FAILURE;
    }
    unsigned int len_word = strlen(markovnode->data);
    if (markovnode->data[(len_word)-1] == '.')
    {
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
void generate_tweet(MarkovNode *first_node, int max_length)
{
    printf("%s", first_node->data);
    for (int i = 1; i<max_length; i++)
    {
        MarkovNode *next = get_next_random_node(first_node);
        while (next == NULL) {
            next = get_next_random_node(first_node);
        }
        printf(" %s",next->data);
        if (check_last_word(next)==0)
        {
            break;
        }
        first_node = next;
    }
    printf("\n");
}


