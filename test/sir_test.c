TEST_CASE(adult_vaccinated,{
    /* Arrange */
int amount_of_nodes = 4;
char user_vaccination_decision = 'e';

node_s nodes[4] = {
  {.age_group = adult, .vaccinated = not_vaccinated},
  {.age_group = adult, .vaccinated = not_vaccinated},
  {.age_group = adult, .vaccinated = not_vaccinated},
  {.age_group = adult, .vaccinated = not_vaccinated}};

/* Act */
vaccination (amount_of_nodes, nodes, user_vaccination_decision);

/* Assert */
CHECK_EQ_INT(adult, nodes[0].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[0].vaccinated);

CHECK_EQ_INT(adult, nodes[1].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[1].vaccinated);

CHECK_EQ_INT(adult, nodes[2].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[2].vaccinated);

CHECK_EQ_INT(adult, nodes[3].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[3].vaccinated);
})

