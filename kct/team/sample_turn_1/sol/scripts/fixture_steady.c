/* TEST FIXTURE - SAMPLE TURN 1 (Captain Astra's call, log 889: Sol's name, labeled as a fixture, run only in a fresh
   state folder, never in the real game). A steady script: the same answers every run.
   Expected: counted, +100 copper (1 silver) to Sol. */
long fn_fixture_steady(long x)
{
    return x * x + 7;
}
