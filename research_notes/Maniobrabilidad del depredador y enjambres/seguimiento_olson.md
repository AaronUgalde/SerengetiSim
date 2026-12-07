# Follow-up literature to Olson et al. 2013 / 2016 (predator confusion → evolved swarming)

Scope: work after 2016 that cites, extends, replicates or critiques:
- Olson, Hintze, Dyer, Knoester & Adami 2013, "Predator confusion is sufficient to evolve swarming behaviour", J R Soc Interface 10:20130305, DOI 10.1098/rsif.2013.0305 (arXiv 1209.3330).
- Olson, Knoester & Adami 2016, "Evolution of swarming behavior is shaped by how predators attack", Artificial Life 22(3), DOI 10.1162/ARTL_a_00206 (arXiv 1310.6012).
- Olson, Hintze, Dyer, Moore & Adami 2016, "Exploring the coevolution of predator and prey morphology and behavior", Proc. ALIFE XV, MIT Press, pp. 250–258, DOI 10.7551/978-0-262-33936-0-ch045 (arXiv 1602.08802).

Method: Semantic Scholar citation lists for all three papers (pulled 2026-12-06), then full-text reading of the most relevant agent-based / RL papers. Each entry is marked **[FT]** (full text read), **[ABS]** (abstract or summary only) or **[META]** (metadata/citation listing only). Citation-count caveat: Semantic Scholar returned more than 100 citing records for Olson 2013 and 52 for the Artificial Life 2016 paper. Most of these are empirical biology or physics papers that cite Olson only in passing.

## Which papers cite Olson 2013/2016 and build on the model? What did they change and find?

### Takeaway
No later paper reuses the Olson Markov-brain predator–prey model unchanged. The follow-ups fall into three groups:
1. **Adami/Hintze-lab infrastructure.** Markov Brains and MABE generalised the evolvable-controller platform.
2. **Neuroevolution and genetic-algorithm herding models.** These include Markowska-Kaczmar, Demšar & Lebar Bajec, and Witkowski & Ikegami.
3. **A post-2019 wave of multi-agent RL papers.** Hahn et al. 2019, Sunehag et al. 2019, Ivanov & Palamas 2022 and Li, Li & Zhao 2023 swap the GA plus Markov network for deep RL. They keep a confusion-like predator or let one emerge.

Olson 2016 (ALIFE) itself is the main extension of Olson 2013. It coevolves the predator's visual system and reports a repeating coevolutionary cycle.

### Cited Findings

**Original group and direct extensions**
- Olson et al. 2016 (ALIFE) coevolve predator vision with prey swarming. They report a repeating predator–prey coevolutionary cycle and present evidence that the predator's visual system drives it. They suggest the cycle could stop if predators evolved a hybrid eye: narrow, high-acuity vision for tracking plus broad, coarse vision for detection. They also propose that the confusion effect may help explain the evolution of complex predator eyes. **[ABS]** — [arXiv 1602.08802](https://arxiv.org/abs/1602.08802); [PDF Adami lab](https://adamilab.msu.edu/wp-content/uploads/Olsonetal2016c.pdf)
- Olson, Knoester & Adami 2016 (Artificial Life 22(3)) compare predator attack modes. Swarming did not evolve when predator confusion was weakened in one condition, but prey still evolved cohesive swarms in another condition. The arXiv version is dated 2013. **[ABS via search snippet]** — [arXiv 1310.6012](https://arxiv.org/pdf/1310.6012); [ResearchGate](https://www.researchgate.net/publication/258083214_Evolution_of_Swarming_Behavior_Is_Shaped_by_How_Predators_Attack)
- Olson, Haley, Dyer & Adami, "Exploring the evolution of a trade-off between vigilance and foraging in group-living organisms" ("many eyes"). Royal Society Open Science, DOI 10.1098/rsos.150135 (arXiv 1408.1906). It is the sibling digital-evolution paper on group-size and vigilance. **[META]** — [Semantic Scholar citations list](https://api.semanticscholar.org/graph/v1/paper/arXiv:1310.6012/citations?fields=title,year,authors,venue,externalIds&limit=100)
- Hintze et al. 2017, "Markov Brains: A Technical Introduction", arXiv 1709.05601. It is the technical reference for the Markov-network controller used by Olson. It cites both Olson 2013 and Olson 2016. **[META]** — [arXiv 1709.05601](https://arxiv.org/pdf/1709.05601)
- Bohm et al. 2017, "MABE (Modular Agent Based Evolver)", ECAL 2017, DOI 10.7551/ecal_a_016. It is the lab framework successor that cites Olson 2013. **[META]** — [S2 citations of Olson 2013, offset 100](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1098/rsif.2013.0305/citations?fields=title,year,authors,venue,externalIds&limit=100&offset=100)
- Fischer, Mostaghim & Albantakis 2018 (GECCO, DOI 10.1145/3205455.3205646, arXiv 1804.08940) and the 2019/2020 follow-up in PLoS ONE (DOI 10.1371/journal.pone.0228879). These evolve Markov-brain animats in groups ("swarm size during evolution") on navigation tasks. There is no predator, but they cite Olson 2013. **[META]** — [S2 list](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1098/rsif.2013.0305/citations?fields=title,year,authors,venue,externalIds&limit=100)
- Other Adami/Hintze-lab Markov-brain papers that cite Olson 2013 are about cognition, not swarming. Examples: Tehrani-Saleh motion detection (ALIFE 2018, arXiv 1804.02508) and Sheneman & Hintze 2017 (Sci Rep). **[META]** — [S2 list](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1098/rsif.2013.0305/citations?fields=title,year,authors,venue,externalIds&limit=100)

**Neuroevolution and GA models of herding under predation (independent groups)**
- Markowska-Kaczmar & Marcinkowski 2020, "Markov network versus recurrent neural network in forming herd behavior based on sight and simple sound communication", Applied Soft Computing 90:106177, DOI 10.1016/j.asoc.2020.106177. Prey and predators are controlled by either a Markov network or an RNN, with parameters evolved by a GA. The study tests how simple sound signals affect herding under predator pressure. It cites Olson 2013 and both 2016 papers. **[ABS]** — [S2 record](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1016/j.asoc.2020.106177?fields=title,year,authors,venue,abstract); [PWr page](https://ai.pwr.edu.pl/publication/000225435-markowska-kaczmar-2020-markov)
- Markowska-Kaczmar & Slimak 2021, "Creating herd behavior by virtual agents using neural networks", KES 2021, Procedia CS, DOI 10.1016/j.procs.2021.08.045. RNN and LSTM controllers are used for both prey and predator. Prey learned to form herds that resisted predator attacks, and LSTM did slightly worse than RNN. **[ABS via search summary]** — [PWr page](https://ai.pwr.edu.pl/publication/000232705-markowska-kaczmar-2021-creating); [dblp](https://dblp.uni-trier.de/rec/conf/kes/Markowska-Kaczmar21.html)
- Demšar & Lebar Bajec, "A Balanced Mixture of Antagonistic Pressures Promotes the Evolution of Parallel Movement" (Sci Rep 2016, DOI 10.1038/srep39428). Also Demšar et al., "Evolution of Collective Behaviour in an Artificial World Using Linguistic Fuzzy Rule-Based Systems" (PLoS ONE 2017, DOI 10.1371/journal.pone.0168876). Both are evolutionary models of grouping that cite Olson 2013 and 2016 (AL). **[META]** — [S2 list for arXiv 1310.6012](https://api.semanticscholar.org/graph/v1/paper/arXiv:1310.6012/citations?fields=title,year,authors,venue,externalIds&limit=100)
- Witkowski & Ikegami 2016, "Emergence of Swarming Behavior: Foraging Agents Evolve Collective Motion Based on Signaling", PLoS ONE, DOI 10.1371/journal.pone.0152756. Swarming evolves from foraging and signalling with no predator, so it is an alternative pathway. Witkowski & Ikegami 2019, "How to Make Swarms Open-Ended?", Artificial Life, DOI 10.1162/artl_a_00288, also cites Olson. **[META]** — [S2 list offset 100](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1098/rsif.2013.0305/citations?fields=title,year,authors,venue,externalIds&limit=100&offset=100)
- Ramos et al. 2019, "Evolving flocking in embodied agents based on local and global application of Reynolds' rules", PLoS ONE, DOI 10.1371/journal.pone.0224376. It cites Olson 2013 and the AL 2016 paper. **[META]** — [S2 list](https://api.semanticscholar.org/graph/v1/paper/arXiv:1310.6012/citations?fields=title,year,authors,venue,externalIds&limit=100)
- Van Diggelen et al. 2022, "Environment induced emergence of collective behavior in evolving swarms with limited sensing", GECCO 2022 (arXiv 2203.11585). Also van Diggelen et al. 2024, "Emergence of specialized Collective Behaviors in Evolving Heterogeneous Swarms" (arXiv 2402.04763). These are evolutionary-robotics swarms that cite Olson 2013. **[META]** — [S2 list](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1098/rsif.2013.0305/citations?fields=title,year,authors,venue,externalIds&limit=100)
- Wen-Chi Yang's selfish-herd line: "When the selfish herd is too crowded to enter" (IEEE SSCI 2017), "Collective Motion as an Ultimate Effect in Crowded Selfish Herds" (Sci Rep 2019, DOI 10.1038/s41598-019-43179-6) and the GECCO 2024 unified selfish-herd model (DOI 10.1145/3638529.3654095). The GECCO 2024 paper models prey as purely self-interested and finds collective motion is evolutionarily stable only when leaders face greater risk than followers. It argues grouping can arise from individual selection alone, with no higher-level mechanism. **[ABS]** — [S2 record](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1145/3638529.3654095?fields=title,year,authors,venue,abstract)

**Multi-agent RL wave (2019–2023)**
- Hahn, Phan, Gabor, Belzner & Linnhoff-Popien 2019, "Emergent Escape-based Flocking Behavior using Multi-Agent Reinforcement Learning" (SELFish), ALIFE 2019, DOI 10.1162/isal_a_00226, arXiv 1905.04077. **[FT]**
  - The predator is fixed and scripted. It moves toward the closest agent, but when several agents are nearby it picks a target at random, a confusion-like distraction. It sticks with a target for a set time, moves at the same speed as prey with occasional bursts, and is limited to turns of ±45° per step. The DQN prey can turn ±90°, and the authors state the aim was to give prey higher maneuverability than the predator.
  - Prey observe themselves, the predator and their n nearest neighbours. The reward is survival only (+1 per step, −1000 when caught). One policy is trained at a time and copied to all agents.
  - Result: flocking with Boids-like alignment and cohesion emerged.
  - The full text contains no reference to Olson (text search of the PDF). — [arXiv 1905.04077](https://arxiv.org/pdf/1905.04077); [ALIFE page](https://thomyphan.github.io/publication/2019-07-01-alife-hahn)
- Sunehag et al. 2019 (DeepMind), "Reinforcement learning agents acquire flocking and symbiotic behaviour in simulated ecosystems", ALIFE 2019, pp. 103–110, DOI 10.1162/isal_a_00148. It uses independent MARL in a three-level food chain (apex predator, mid predator, prey), run in 3D physics with tens of agents and in a 2D gridworld with up to thousands. No rewards are hand-designed for coordination. It reports substantial within- and cross-species coordination, including flocking. Whether it cites Olson was not checked. **[ABS]** — [UCL Discovery record](https://discovery.ucl.ac.uk/cgi/export/eprint/10090817/HTML/discovery-eprint-10090817.html); [ALIFE 2019 programme](https://2019.alife.org/programme/contrib/95/)
- Ivanov & Palamas 2022, "Collective Adaptation in Multi-Agent Systems: How Predator Confusion Shapes Swarm-Like Behaviors", arXiv 2209.06338 (preprint; no peer-reviewed venue found). It cites Olson 2013 (as ref. [16]) and Olson 2016 AL (ref. [35]). **[FT]**
  - Built in Unity ML-Agents. Prey have bipedal humanoid bodies and need several steps to turn.
  - Confusion is implemented as a predator "memory model". The predator chases the nearest prey if fewer than two prey are inside its vision radius; otherwise it switches to the prey that entered its vision radius most recently.
  - Prey maximum velocity is 20% lower than the predator's.
  - Two prey perception models: local (LOM, prey see the predator only within range) and global (GOM, prey always see the predator).
  - Reported conclusions: dilution of risk underlies group formation; predator confusion matters more for more complex social behaviour; dilution can itself arise from confusion.
  - The authors explicitly leave predator coevolution (for example, the predator narrowing its view angle) out of scope. — [arXiv 2209.06338](https://arxiv.org/abs/2209.06338)
- Li, Li & Zhao 2023, "Predator–prey survival pressure is sufficient to evolve swarming behaviors", New J. Phys., DOI 10.1088/1367-2630/acf33a, arXiv 2308.12624. Its title directly echoes Olson 2013. **[FT of arXiv v1]**
  - Method: predator–prey co-learning with mixed cooperative-competitive MARL. Rewards are survival only (prey −1 if caught, predators +1).
  - Prey evolve flocking under open or periodic boundaries and swirling (milling) in confined arenas. Swarm density and polarisation rise steadily.
  - Predators evolve a dispersion tactic (charge the centre, then pick off isolated prey) and marginal (edge) predation. Predators also show *emergent* confusion: they slow down and stall when the target merges into a flock.
  - Agents are force-driven point bodies. Parameters: max speed 0.5 or 0.3 m/s, max linear acceleration 1 m/s², max angular velocity 0.5 rad/s (the table gives one value for both species). Agents observe a topologically limited set of the nearest neighbours and predators. — [arXiv 2308.12624](https://arxiv.org/abs/2308.12624); [NJP DOI](https://doi.org/10.1088/1367-2630/acf33a)

**Physics and statistical-mechanics models citing Olson 2013 (not evolutionary)**
- Ramos-Guasca & Hurtado-Heredia 2026, "Collective spatial organization and predation efficiency in a topological Vicsek model with a confusion-limited predator". The DOI 10.1016/j.physd.2026.135481 is a Physica D identifier, but Semantic Scholar lists the venue as Physica A, so the journal is unresolved. **[META only; abstract not available]** — [S2 record](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1016/j.physd.2026.135481?fields=title,year,authors,venue,abstract,journal)
- Klamser & Romanczuk 2021, "Collective predator evasion: Putting the criticality hypothesis to the test", PLoS Comput Biol, DOI 10.1371/journal.pcbi.1008832. Also Klamser et al. 2021, "Impact of Variable Speed on Collective Movement" (Front. Phys.). Mohapatra et al. 2019 and 2025 (Sci Rep) study predator–prey and flock responses to repeated attacks. Papadopoulou et al. 2022–2026 study pigeon and starling collective escape. All cite Olson 2013. **[META]** — [S2 list](https://api.semanticscholar.org/graph/v1/paper/DOI:10.1098/rsif.2013.0305/citations?fields=title,year,authors,venue,externalIds&limit=100)

### Inferences
- The "evolvable controller + confusion predator" paradigm has moved from GA + Markov brains (Adami/Hintze lab, 2013–2016) to MARL (2019–2023). The core claim is preserved: survival pressure from a predator is enough for grouping. The RL papers change what the predator is (scripted vs. learning) and how confusion is produced (hard-coded vs. emergent).
- Li et al. 2023 is the closest thing to a modern conceptual replication, with a stronger claim: swarming appears even without an explicit confusion term once predators also learn.

### Gaps
- Not checked: the full Google Scholar "cited by" list. Semantic Scholar pages beyond offset 200 for Olson 2013 were not read.
- Not read in full: the Witkowski, Demšar, Markowska-Kaczmar 2020, Sunehag, van Diggelen and Ramos-Guasca papers. Their specific changes and results are not confirmed beyond abstracts or titles.
- Not found: any work matching the names "Monter et al.", "Costa" or "Ha" on predator-driven swarming. Searches were too limited to confirm or rule these out.

## Has anyone independently replicated the Olson result? With what outcome?

### Takeaway
No faithful, independent re-implementation of the Olson 2013 Markov-network model was found. Several independent groups report *conceptual* replications with different substrates: RL in Hahn 2019, Ivanov 2022 and Li 2023, and GA+RNN/Markov networks in Markowska-Kaczmar 2020/2021. All report that grouping or flocking emerges under predation. The closest analogue to Olson's confusion mechanism is Ivanov & Palamas 2022, and they conclude dilution is enough for grouping, with confusion mattering for more complex behaviour.

### Cited Findings
- Hahn et al. 2019: a target-randomising (confusion-like) predator plus survival-only RL produced Boids-like flocking. This was independent of the Adami lab and did not cite Olson. — [arXiv 1905.04077](https://arxiv.org/pdf/1905.04077)
- Ivanov & Palamas 2022 cite Olson as the source hypothesis. They report "the dilution of risk factor is sufficient to evolve group formations". In their account, confusion "could play an important role" in collaborative behaviour. — [arXiv 2209.06338](https://arxiv.org/abs/2209.06338)
- Li, Li & Zhao 2023: survival-only coevolutionary MARL produced flocking and swirling, with density and polarisation increasing over training. — [arXiv 2308.12624](https://arxiv.org/abs/2308.12624)
- Markowska-Kaczmar & Slimak 2021: prey with evolved or trained RNNs formed herds that resisted predator attacks. — [PWr page](https://ai.pwr.edu.pl/publication/000232705-markowska-kaczmar-2021-creating)

### Inferences
- The qualitative result (predation pressure → grouping) is robust across substrates: Markov networks, RNNs and deep RL. The *specific* Olson claim that confusion is the decisive factor is less settled. Ivanov finds dilution suffices, and Li finds confusion emerges rather than being needed as an input.

### Gaps
- No study was found that reuses Olson's published code or parameters to reproduce the swarm-density and predator-attack-efficiency curves.

## Are there critiques or failure cases (swarming not evolving, dependence on parameters)?

### Takeaway
There are three explicit critiques or failure cases:
1. **Li et al. 2023 critique the confusion implementation.** Making attack success depend inversely on the number of visible prey builds in a density advantage, so clustering is "as anticipated". It is effectively a swarm-dependent reward.
2. **Hahn et al. 2019 report a failure case.** RL prey flocked even though simply turning away from the predator gave *higher* individual survival. The authors read flocking as a Nash-equilibrium trap.
3. **Parameter sensitivity in Olson's own work.** Olson's own AL 2016 paper shows that weakening confusion can stop swarming from evolving.

No published critique specifically of Markov brains or of clonal prey / group selection was found.

### Cited Findings
- Li et al. 2023 argue that earlier work often uses rewards that are "swarm-dependent", i.e. hand-crafted to favour swarming. On Olson (their ref. [13]), they write that it "implicitly assume[s] the attack efficiency is inversely proportional to the number of prey visible to the predator due to confusion". As a result, prey in low-density areas are removed faster, "resulting in a clustering phenomenon as anticipated". They note "a similar confusion mechanism" in their ref. [15]. — [arXiv 2308.12624](https://arxiv.org/abs/2308.12624)
- Hahn et al. 2019 found that a hand-coded "TurnAway" policy (just turn away from the predator) gave the best per-agent and swarm survival. The RL agents never found it. The authors propose that staying in the swarm is a Nash equilibrium, comparable to mutual defection in the Prisoner's Dilemma. Their training scheme copies one learner's policy to all agents, which is a homogeneous, clonal-like population. — [arXiv 1905.04077](https://arxiv.org/pdf/1905.04077)
- Ivanov & Palamas 2022 report design sensitivities:
  - Without a wall-collision penalty, prey collapse into a degenerate "picking a corner" strategy.
  - Prey speed was set 20% below the predator's to prevent "constant circular chasing".
  - The local-perception model is described both as showing "near-perfect grouping" and as adopting "selfish, solitary survival strategies". The paper's text is internally inconsistent on this point.
  - Source: [arXiv 2209.06338](https://arxiv.org/abs/2209.06338)
- Olson, Knoester & Adami 2016 (AL): decreasing the effectiveness of predator confusion can result in prey no longer evolving swarming. — [arXiv 1310.6012](https://arxiv.org/pdf/1310.6012) (via search snippet)
- Ivanov & Palamas also argue that Hahn et al.'s random target choice adds inconsistency to predator behaviour. They replace it with a deterministic memory rule. — [arXiv 2209.06338](https://arxiv.org/abs/2209.06338)

### Inferences
- How confusion is implemented (an attack-success penalty, random retargeting, or most-recent-entrant retargeting) is a design choice that can largely predetermine whether grouping is favoured. Li et al. are the clearest published statement of this concern.
- Homogeneous or clonal prey appear in Olson's setup and in Hahn's shared-policy training. This may inflate cooperation relative to individual-selection models. Yang's selfish-herd work (GECCO 2024) shows collective motion is ESS-stable only under specific risk distributions. This is an inference; no paper found states it as a direct critique of Olson.

### Gaps
- Not found: a published critique targeting Markov brains as a substrate, or Olson's group-selection/clonality assumption specifically.
- The exact Olson 2013 prey-genome setup (one genome per swarm) was not re-verified in this session.

## Do any vary predator maneuverability or sensing and report effects on swarming evolution?

### Takeaway
Predator *sensing* has been varied. Olson 2016 (ALIFE) coevolves the predator's visual system and finds it drives a coevolutionary cycle. Ivanov 2022 varies *prey* sensing of the predator (local vs. global perception). Predator *maneuverability* is set asymmetrically in several models but is not systematically varied as an experimental factor in any paper found:
- Hahn: predator turns at most ±45° per step, prey up to ±90°.
- Ivanov: prey are 20% slower than the predator and turn slowly because of their bipedal bodies.
- Li: max angular velocity 0.5 rad/s and max speed 0.5 or 0.3 m/s; the table gives one value for both species.

### Cited Findings
- Olson et al. 2016 (ALIFE): coevolution of predator vision and prey swarming. The predator's visual system is identified as the main driver of the cycle, and a hybrid narrow+broad eye is predicted to end it. — [arXiv 1602.08802](https://arxiv.org/abs/1602.08802)
- Olson, Knoester & Adami 2016 (AL): the predator's *attack mode* is varied and shapes whether swarming evolves, as the title states. — [arXiv 1310.6012](https://arxiv.org/pdf/1310.6012)
- Hahn et al. 2019: predator turning is fixed at ≤45° per step to give prey higher maneuverability. Same base speed with occasional predator bursts. This was not varied. — [arXiv 1905.04077](https://arxiv.org/pdf/1905.04077)
- Ivanov & Palamas 2022: prey maximum velocity is 20% below the predator's. Prey perception models: LOM (local, predator seen only within range) vs. GOM (global, predator always visible). GOM had the fewest casualties and best grouping metrics. Predator turning was not varied. They mention predator view-angle narrowing as possible future coevolution. — [arXiv 2209.06338](https://arxiv.org/abs/2209.06338)
- Li et al. 2023: max speed of 0.5 or 0.3 m/s and max angular velocity 0.5 rad/s, as environment parameters. Boundary conditions are varied: open/periodic boundaries give flocking, confinement gives swirling. No systematic sweep of predator maneuverability was found in the arXiv v1 text. — [arXiv 2308.12624](https://arxiv.org/abs/2308.12624)

### Inferences
- Systematically varying predator turning rate or agility (relative to prey) and measuring the effect on the *evolution* of swarming looks like an open gap in this specific literature. Speed and turning ratios are usually fixed by hand to avoid degenerate outcomes, such as endless circular chases or prey that cannot be caught.

### Gaps
- The full text of Olson 2016 (ALIFE) was not read, so the details of which vision parameters coevolve (view angle, retina resolution) are not confirmed here.
- Whether Ramos-Guasca 2026 (Vicsek model with a confusion-limited predator) varies predator turning or sensing is unknown, because its abstract was unavailable.
- The NJP final version of Li et al. may contain predator-speed comparisons (0.5 vs 0.3 m/s) that were not extracted.

---

**Update 2026-12-07.** Li, Li & Zhao 2023 parameters were verified verbatim from the arXiv v1 appendix (Table 1). Agents observe exact relative positions and headings of 6 allies and 6 adversaries. Max angular velocity is 0.5 rad/s with Δt = 0.1 s, i.e. 2.9° per step for both species. Speeds are 0.5 vs 0.3 m/s; the 1:1 ratio is the default. The 0.5 vs 0.3 comparison noted above is therefore a speed-ratio variant, not a turning sweep. See `LITERATURA.md` (section on Li) and the sweep results in `RESULTADOS.md`.
