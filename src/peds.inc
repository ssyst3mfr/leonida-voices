// Genere par tools/gen_peds.py (noms de modeles du jeu). Ne pas modifier a la main.
// accents : african american antillais brazilian british cuban german haitian italian jamaican latino newyork quebec russian southern
static const char* const kAccentIds[] = {"african", "american", "antillais", "brazilian", "british", "cuban", "german", "haitian", "italian", "jamaican", "latino", "newyork", "quebec", "russian", "southern"};
struct PedProfile { uint64_t model; char gender, age; const char* role; uint8_t w[15]; bool named; };
static const PedProfile kPedProfiles[] = {
    {0x00541a3823676e19ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_local_swim_mixed_mid_00
    {0x005eecf9d1881384ull, 'm', 'y', "young hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_m_y_aa_hiphopbeachparty_mixed_mixed_mid_00
    {0x0067870d24445e05ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_royce
    {0x00743078f6324b6eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_emvdl_f_00
    {0x00f91e15ecd4bd2cull, 'm', 'x', "biker", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // fro_bikbr_m_01
    {0x01040332d54a61e7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_m_03
    {0x014aef1483635512ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_luis
    {0x01e2d745e6017e7full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hhac_f_00
    {0x01e731f3aabb419bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stlth_m_00
    {0x01ff96cddaa6b347ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_chart_bachelor
    {0x0203e5bdba01a90dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_recrd_f_00
    {0x020cc2a7ede77d63ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopam_m_00
    {0x021677e295606662ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_randy_kozlov
    {0x021c595fb5493075ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_meet_f_00
    {0x02443777af59b85full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_monk_f_00
    {0x0273b6861bee4f7bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_chester
    {0x027e03fe868f7130ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_mc_policedispatch_00
    {0x02db487381e8c063ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lx_policeboat_00
    {0x02df496e0482eb58ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_lori_heder
    {0x02e31381454d4342ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_02
    {0x0323ea959daf6d5cull, 'm', 'x', "local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_activewear_casual_mixed_low_00
    {0x033f17df59f39f96ull, 'f', 'x', "local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_localbeachpop_mixed_mixed_high_00
    {0x0369378670637e5eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vrpo_m_00
    {0x03a060c84b5ac02full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_tortr_m_01
    {0x03a4cc467e25a67bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_gay_swim_mixed_mid_00
    {0x040e348e159858bdull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_final_m_01
    {0x04531ad4b3db3b07ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_alicia
    {0x045ac109d9567a91ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_zach
    {0x04a2995714cc7dc2ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_frwyc_f_00
    {0x04a809e3ac04cbc5ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lx_policeambient_00
    {0x04bddbe3cca0cb0bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_overp_f_00
    {0x04c88e1ec413a1a2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mom_msevn_m_00
    {0x0520920fdf951443ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_raul
    {0x05d222c30ca3ee6dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopam_m_01
    {0x05e34e142a69ab81ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mendez
    {0x05f1b42e19f965b4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cpdwn_m_00
    {0x05fe32fb3876d61dull, 'f', 'm', "office worker", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_f_m_aa_corporate_formal_mixed_high_00
    {0x0632fbb26b014c15ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_allam_f_00
    {0x0641dbe7df743282ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_overp_m_00
    {0x0668f2b9dc3565bcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_srs_meet_m_01
    {0x066c599259bed553ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_raid_f_00
    {0x068490b0dff2cd9cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_petra_navarro
    {0x0697e7006f780e72ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_mugms_f_00
    {0x06d67c9f1d4cb807ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_steal_f_02
    {0x071315ba7c5d81b1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sepco_m_00
    {0x072626b62cd9ec20ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ho_par_tattoo_f_00
    {0x0766bcb03da7caa1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_drvai_m_02
    {0x078cc8019e6f59ccull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_gabriel
    {0x07b989cb289221eaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopoa_m_01
    {0x07f303f56853e280ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dylan_mac
    {0x07f4c803d9744b83ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_photographer_00
    {0x0833edc9d59ba974ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_dlr_miss_f_00
    {0x083aaead01243a3cull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ie_copsc_m_02
    {0x0843e9b9b54c48e0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_operatorferry_00
    {0x0870a89dfbaa8de1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_annabelle
    {0x08e0a12ead79ff7full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_nolan_crockett
    {0x0919d05fdcaf3819ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_policeairport_00
    {0x09277d92126e5cdbull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_promo_f_00
    {0x0947ceab51dce8e2ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_chase_f_00
    {0x0956ba27f24bbcb1ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_wb_policeambient_00
    {0x096f5c5e520dec14ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_ufoara_m_02
    {0x0988800ad6187d83ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_f_00
    {0x09938a9198d6dfa5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_prep_m_00
    {0x09ba59df13c72376ull, 'f', 'y', "young hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_f_y_aa_hiphop_casual_mixed_mid_00
    {0x09ce0a6322203f18ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_plnsh_m_02
    {0x09f52475b7518ae5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_genpop_casual_mixed_low_00
    {0x0a231e3cf60fec44ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_marco
    {0x0a4e18714773f84dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_duit_m_00
    {0x0a6895fe9887e668ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_frankie_delight
    {0x0a83154792fea6e3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_wb_loriscotthairbeauty_00
    {0x0a9c6cb85d6dce81ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_warehouseworker_00
    {0x0aa84a3f004d67aeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cnvst_m_00
    {0x0b0844e16de4a070ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_wb_oomph_00
    {0x0ba6fe494dc3d7f6ull, 'm', 'x', "local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_localbeachpop_mixed_mixed_mid_00
    {0x0baf7d0d002f6ffeull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vb_policeambient_00
    {0x0bd0c5ca1bb4a530ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_prolo_f_02
    {0x0c11c6fba9c2772eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cryptonut
    {0x0c2e54786dd5ed54ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sdliv_f_00
    {0x0c4bd02f8ec006f2ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_carwashstaff_00
    {0x0c513e8f4b062843ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_weedg_m_01
    {0x0c84aba1da98953eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rosebud
    {0x0c9a8ed76ff8c53aull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vb_tacticallight_00
    {0x0cb1103a5f52c924ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secrevbcs_chainsawman_m_00
    {0x0ccd4bbf3d72118full, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_drivertrain_00
    {0x0ccdf20cae364134ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_house_f_01
    {0x0ceb8a08cc4a588dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_genpop_mixed_mixed_mid_02
    {0x0d21e6684d53c339ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_steal_f_01
    {0x0d4889a68a1d79fbull, 'f', 'x', "gym regular", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_fitness_sport_xxl_mid_00
    {0x0d5f11835a40a9eaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmcr_m_00
    {0x0d798f6bcb8c0801ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_loggingworker_00
    {0x0e4114f83ab8ab04ull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_swim_xxl_low_00
    {0x0e60896e7de02d39ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kordell_grant
    {0x0e74c4163ad30a83ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cstun_m_00
    {0x0eb362b47a82cc31ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discoasp_m_00
    {0x0f020235cf8c75c3ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_securityguard_00
    {0x0f449c920c32c876ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_evelyn_andrews
    {0x0f5d064738f8c03eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dumpster
    {0x0f635103ce08a16eull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_ha_kurtsbarber_00
    {0x0fbac237fca88135ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_helipadoperator_00
    {0x0fd35875f1e1407eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_floyd_martin
    {0x0feb4e18559aab0eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_big_mike
    {0x0feee7c7c8773cbaull, 'm', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_genpoprural_casual_xxl_mid_00
    {0x0fffdd3e009c810bull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_skatewear_casual_mixed_mid_00
    {0x1004a37eaecc10a3ull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_kl_genpop_casual_mixed_mid_00
    {0x10300286a890fa8aull, 'f', 'x', "tweaker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_f_x_aa_tweaker_mixed_mixed_low_00
    {0x103020a1f7115084ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cjbit_m_00
    {0x10328931058ed165ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discoscmg_m_00
    {0x1048f469dbfdc103ull, 'f', 'y', "young sugar baby", {0, 25, 0, 15, 0, 0, 0, 10, 0, 5, 30, 0, 0, 15, 0}, false},  // a_f_y_aa_sugarbaby_casual_mixed_mid_00
    {0x104fc936332e200bull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vb_policeambient_00
    {0x108784dacf931e96ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_ccart_m_00
    {0x10998ccad8ecaa4cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_yolanda
    {0x10cb237f2557688dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cpdwn_m_02
    {0x11321b7796ded18dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cordite_brown
    {0x1133d9b77574b08aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_chop_m_01
    {0x117193117ac9cc6bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_kidnp_f_01
    {0x118cb1f954bad665ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_f_00
    {0x11ce72690bb236bcull, 'm', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_tourist_casual_mixed_mid_00
    {0x11e0b47201514106ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_escrt_f_01
    {0x11ea70952f917798ull, 'f', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lx_firefighteruniform_00
    {0x1210d94bbfef7b56ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_diego_lamora
    {0x12129cabe5ac2001ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_red_m_00
    {0x122bcec84e89ab75ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_kl_psychic_00
    {0x12b5f77fad7bc664ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_airlineattendant_00
    {0x12cccfd1c4422f3aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ndp_m_00
    {0x12cd96ff8452592aull, 'f', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_coastguard_00
    {0x12dcf71ccf066620ull, 'm', 'o', "older party retiree", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_o_aa_retireeparty_mixed_mixed_mid_00
    {0x130e69f524a3f752ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_gboat_m_00
    {0x1360ae277e105942ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hitman
    {0x1386fb9cbdd1aee0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_deal_m_00
    {0x138d0fad85de3de1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_selina
    {0x13bb5f7616899f6dull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_genpop_casual_mixed_mid_00
    {0x13bf14b6f32fe3deull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discoba_m_00
    {0x13cf8dd2d23de0c4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_murder_m_00
    {0x13d35083c674335aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_janet
    {0x13e5cb753b3ee0e4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pent_m_02
    {0x14d45c85ef35f23eull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ha_policedispatch_00
    {0x14ede979c8393a5cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pent_m_04
    {0x152b48cff549f2b4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_cbo_cbint_m_01
    {0x1532e68f8cbdf5a2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_wheel_m_01
    {0x1535286548f31f9bull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_m_x_aa_trucksurf_mixed_mixed_mid_00
    {0x15ae540597c72deaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_fwypr_m_00
    {0x15e77883a0791f7eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_deal_f_00
    {0x15f5fcd02a72293bull, 'f', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_securityguard_00
    {0x16073856c0bac7f1ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_policedispatch_00
    {0x1624e1a96e07bb8eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_maleek_rivers
    {0x164cd403622702f8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_cemeterycaretaker_00
    {0x1658efe04ffbad08ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_delights_bartender
    {0x169a8ede5ed1776cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_ha_sarasunisexsalon_00
    {0x16b498393ad7410cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stick_m_00
    {0x16b8c33402f3ddc5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_maryam_ansari
    {0x16bad74eb88521a8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_parkingattendant_00
    {0x16e2022ec6691bb4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_drive_f_01
    {0x16ef8d8fbb7f364eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dealergoon_joe
    {0x171168be95a8dd8cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_rescu_m_00
    {0x1724f9b1e111e3faull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dtmel_m_00
    {0x17660b207fce35baull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hollow_earther
    {0x176c58dfc86b7708ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_f_03
    {0x177df0988d6088b1ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_bowl_f_00
    {0x1790f600f07b321bull, 'f', 'm', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_m_dirtycops_00
    {0x17b657e1461b5610ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_rmdppk_m_00
    {0x1845bba8ca2941beull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_srs_meet_f_00
    {0x184ca4d03e5b4cecull, 'm', 'o', "older local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_o_aa_local_swim_mixed_high_00
    {0x186203f95f2451f4ull, 'f', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vd_firefighteruniform_00
    {0x186ddf6f4b4d496cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_homeslice_00
    {0x1884a5cff263fe4full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_f_00
    {0x18cfe8deeb846f47ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_viper
    {0x18d9c65d3a007740ull, 'm', 'o', "older tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_o_aa_tourist_swim_mixed_high_00
    {0x193de05cad8d5822ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_ufoara_m_00
    {0x19431ba83d4db6e4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_priso_m_00
    {0x19bb042a267e2a4full, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lx_policedispatch_00
    {0x19c1dcf503e4d576ull, 'f', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_securityguardbank_00
    {0x19d7f5abca57a350ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_final_m_01
    {0x1a049fe050352de6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_dog_m_00
    {0x1a27d83833e23b98ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cellerica_lauren
    {0x1a38f51c9bfa7127ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bnkrg_m_00
    {0x1a9f44711fcc6bceull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vb_policedispatch_00
    {0x1aa94502406bde34ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_wpnex_m_00
    {0x1ab9698a8a1e76b4ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_winerystaff_00
    {0x1ac332332a7e7c3full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_boobie_ike
    {0x1ae60de792a37be1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_snach_m_00
    {0x1b40cbe9b70a631bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jerry_turner
    {0x1b71c0464b576133ull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_ca_tourist_mixed_mixed_mid_00
    {0x1bc6b5db57bd4c83ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_f_01
    {0x1bd8d11113f52f91ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_steal_m_00
    {0x1bea588acacf75adull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, true},  // cs_dirtycop_02
    {0x1c0ba62837cb6fdcull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_deal_cook_m_01
    {0x1c472ccdcb0cf27dull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_taxidriver_00
    {0x1c7d4a140580ec40ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_airfieldoperator_00
    {0x1d37423fbf83f041ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ws_policedispatch_00
    {0x1d63da0dcfa98a51ull, 'f', 'x', "trailer park local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_trailerpark_mixed_mixed_low_00
    {0x1dbef8dde258d670ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vd_policedispatch_00
    {0x1dc1331c2359210eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_kidnp_m_01
    {0x1e390c80bff96866ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_armcr_m_01
    {0x1e6090b73399f358ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_dtchdt_m_00
    {0x1e7aa0a8d5b374b2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mlm_initi_m_00
    {0x1e897adb5412897aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_plane_m_00
    {0x1ea232f940b6ca08ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_donatello_assistant
    {0x1ebab311d07daa18ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_boat_f_00
    {0x1ebd53119afb0251ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_party_m_01
    {0x1f43afcf42af58b2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_burim
    {0x1f93a5f275dcad4full, 'f', 'o', "older tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_o_aa_tourist_swim_mixed_mid_00
    {0x1fbf3726a9b86031ull, 'f', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_f_m_finalchapter_00
    {0x1fcbb1c72c678314ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_speedwaystaff_00
    {0x201823ead37caabaull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_f_x_aa_yoga_sport_mixed_mid_00
    {0x201899b2a249f0fcull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_policedispatch_00
    {0x203b84a16ba6bc77ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_genmechanic_00
    {0x205a40d736513aebull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_surcrd_f_00
    {0x205d65e73689d8a8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_secdd_m_01
    {0x206af37d527cb3e0ull, 'm', 'm', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // g_m_m_fap_01
    {0x2078e097d8983d22ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_policeboat_00
    {0x20964ab19373c6eaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_motel_m_00
    {0x20b250a3ce3a92f8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_nervc_m_00
    {0x20f697958ba8b9f9ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dtmel_f_00
    {0x212d3bab98251ffbull, 'f', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_securityguardprison_00
    {0x2155ede2cf668998ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_monk_m_00
    {0x21746b0a4d1e1a23ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_confr_m_00
    {0x2185b6ef78705188ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_hankswafflesstaff_00
    {0x21976fde3ad55f1dull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_fro_gasme_00
    {0x21ada89b44b3b02cull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_pg_policedispatch_00
    {0x21b70666a2511c22ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_local_swim_mixed_high_00
    {0x21c1df7d91b09723ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_panch_m_00
    {0x21e1b093672cb59cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_felixtheten
    {0x2219d37a88504e63ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzmba1_m_00
    {0x227c0e58d6ca2af2ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_marinastaff_00
    {0x228c23c0ed1ed974ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_tacticallight_00
    {0x229de0fc083fd0e7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_bank_m_00
    {0x229fc8cadf672d36ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_pool_shark
    {0x22c376d030cdf55eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_veh_m_02
    {0x22d974e690678ac9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cti_pil_rd_bc_m_00
    {0x22e42094ed6623d4ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kl_policeboat_00
    {0x22eac394b6342fa6ull, 'm', 'y', "young basketball player", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_m_y_aa_basketball_sport_mixed_mid_00
    {0x22ec86050bbf5e5dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mike_jimenez
    {0x23a7832683914ddcull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_dj_pretzel
    {0x23b5b687d4c3e8e8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_drvai_m_00
    {0x23d9994578f8d903ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cstun_f_00
    {0x2476afbfa30521fdull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_mech_stfc_f_00
    {0x24ebde8c8d81e063ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_chop_00
    {0x24fdb1d481f8d0eeull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_sprunksecurity_00
    {0x2521655e94e6119full, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_wb_policeambient_00
    {0x253f301dea35b4acull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_bartenderdive_00
    {0x25639bb3d981e7d1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dick_pic
    {0x2565ff1b35c166f7ull, 'f', 'm', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // g_f_m_fap_02
    {0x258cca41b434492cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vrge_m_00
    {0x25aaf93c4a9f21e7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_m_00
    {0x25e93053dedf2db5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secredim_m_00
    {0x26482fb9889c1e57ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_psmug_m_02
    {0x26bd40acd01a6d6dull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_m_01
    {0x26dc2f267b6062abull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_hotel_m_01
    {0x271c0ac455253a38ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_fastfoodmarbles_00
    {0x2769a10c1860fa0aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bdcw_m_00
    {0x278da38a71ea8d8aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_psmug_m_00
    {0x2791da91d3166de9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_wb_loriscotthairbeauty_00
    {0x27b65ca068868be3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_fshsk_f_00
    {0x27ba37e08def0eadull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_stadm_m_00
    {0x27bc7450a8632e33ull, 'f', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_genpoprural_casual_xxl_mid_00
    {0x28d7f90b879eba6cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_m_00
    {0x2916a0d48994052dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_cont_f_00
    {0x291d791ac94a7815ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_policedispatch_00
    {0x292ce54b9c729be0ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_tacticallight_00
    {0x29579656fc2e790bull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_warehouseworker_00
    {0x29d309f3ec502aa1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmrb_m_00
    {0x2a0da1d605fb260aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pent_m_03
    {0x2a183feb65e84a8cull, 'm', 'y', "young hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_m_y_aa_hiphop_casual_mixed_mid_00
    {0x2a46f54d26bb9102ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_escrt_f_00
    {0x2a48446c69f9d5faull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_naked_john
    {0x2a56eac630fcf4b4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_psmug_f_01
    {0x2a64933eda590b72ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_mech_stfc_m_00
    {0x2a82e069456dd26bull, 'f', 'x', "biker", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // fro_bikbr_f_01
    {0x2aa71832ad015761ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sexrb_f_00
    {0x2af6ec227838957dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stinf_m_00
    {0x2b08683b167608fbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_iris
    {0x2b0c04be04a78598ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dodo_steve
    {0x2b13d818f3e5e50dull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ha_policeambient_00
    {0x2b427d82037fda87ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_emvdl_m_01
    {0x2b5d69dd7dec6241ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_mc_policeboat_00
    {0x2b7c732faac1d224ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bert
    {0x2bebcc7a03e6177aull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, true},  // cs_construction_boss
    {0x2c529aea3ffa98f3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cpdwn_f_00
    {0x2c64423b094a6075ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_gscon_m_00
    {0x2cc413865d37e948ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_f_00
    {0x2ccbf27af5a4fd11ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_f_02
    {0x2d01873c887f0976ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_nicole
    {0x2d0764b63ae0cb7eull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_streetwear_casual_mixed_mid_00
    {0x2dd59d7809e34d73ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secrearo_f_00
    {0x2de4e3d1b93c314eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_beach_m_00
    {0x2e0be5dda43488d6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_kbos_radr_m_00
    {0x2e4f667a9d1b7dfaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jackson_strap
    {0x2e713f3a837dde71ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ca_policeambient_00
    {0x2e7fc7fece246c89ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_null
    {0x2eba96a1a9ca9c32ull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_raver_nightlife_mixed_mid_00
    {0x2f222615661d4881ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_csban_m_00
    {0x2f4487a8dd5771fcull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_hotel_f_00
    {0x2f6264c5fc1b2d65ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_party_m_02
    {0x2fe64dea52dc13ebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cecilia_richardson
    {0x300908822906a50cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_courtney
    {0x301ae4367f491ee3ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_barstaffcasual_00
    {0x30449583bb71d74bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_05
    {0x307fdbb5e2d7b09bull, 'f', 'y', "young local out partying", {8, 24, 0, 0, 0, 15, 0, 15, 0, 8, 30, 0, 0, 0, 0}, false},  // a_f_y_aa_localnightlife_casual_mixed_mid_00
    {0x30a6255a6b11be68ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_veh_m_03
    {0x30f602cd4a502db8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_scarlet_sun
    {0x312801a48b34c518ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_out_of_towner
    {0x313134f362f52afeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_the_destroyer
    {0x31409ce62c250bdeull, 'f', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_f_m_koltandassoc_00
    {0x319748de90ce237cull, 'm', 'x', "dancer", {0, 25, 0, 15, 0, 15, 0, 10, 0, 0, 35, 0, 0, 0, 0}, true},  // cs_mario_the_dancer
    {0x31a9a62a9da79584ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_death_m_00
    {0x31af7a67d00a3da8ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_frankswaffles_00
    {0x31f0e37aa5642885ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_pg_pearlhousesalon_00
    {0x3242bde393884576ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_policeboat_00
    {0x3259e6622dd83e06ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_nervc_f_00
    {0x326c6b5ffbc242a2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cass
    {0x326d9d8326b0aab7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_final_m_00
    {0x3294430ca07d09dfull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dorean
    {0x32b8fa7faef12b7cull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_shootingrangeworker_00
    {0x32baaea3ff5d1245ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dtft_f_00
    {0x32ef184baedca8abull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bdcr_f_00
    {0x32f1634ae46fb05cull, 'm', 'x', "redneck partier", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_partyredneck_mixed_mixed_mid_00
    {0x33298711985dce49ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_boat_m_00
    {0x333c501a75b8ff90ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ant_chase_f_00
    {0x33898c719c699042ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mom_msevn_m_01
    {0x339426c6c267f239ull, 'f', 'm', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // g_f_m_san4san_00
    {0x33bb65fb724a09d4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_m_03
    {0x34171362b670a572ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_justin_tipman
    {0x3425175ea74efae5ull, 'f', 'x', "trailer park local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_trailerpark_casual_xxl_low_00
    {0x344fa2b9a6aea164ull, 'm', 'm', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // g_m_m_fap_02
    {0x3476b4c63ccbbcfdull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jordan
    {0x34a9dd59a49d9f1eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_escrt_m_01
    {0x34ac974d6ddd663eull, 'f', 'x', "local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_activewear_casual_mixed_mid_00
    {0x34af2eecfa13bbaeull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_ha_kurtsbarber_00
    {0x34e708a23009ddb6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bailey
    {0x350eec4e368cd615ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ca_policedispatch_00
    {0x35378e080459456full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_smgrb_m_00
    {0x3540f0744e04d1e1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jeremy
    {0x355c5af5d2e876c4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_scuff_f_00
    {0x3579e24182108f8cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_finale_m_00
    {0x3586da97eccb1157ull, 'f', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_genpoprural_mixed_mixed_mid_00
    {0x35876c80fdfd1d3bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jimmy_speargunguy
    {0x359c45c3dc9c9e9cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_genpop_casual_mixed_mid_00
    {0x35bf247557b3778bull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gange_m_03
    {0x36421155ff8d5852ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_dstrc_m_01
    {0x365a08f807bb1e87ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_gasfu_m_00
    {0x36c6dfe548d27fd5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_scooterbros_00
    {0x36cb5213a45139f9ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_kl_policedispatch_00
    {0x3746f6d0a9f151e2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_sandy
    {0x3750017f716982a9ull, 'f', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // s_f_x_aa_clubdj_00
    {0x37e46824de0001a9ull, 'm', 'm', "office worker", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_m_aa_corporate_formal_mixed_high_00
    {0x37f16bbd3cf82bd9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_drive_m_00
    {0x37fc1f5f3b522e62ull, 'm', 'o', "older local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_o_ca_activewear_casual_mixed_mid_00
    {0x3812a0bcf4385975ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_f_00
    {0x3851ba184dd7803full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_qqclb_f_00
    {0x385ac351704c7b26ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_beinf_m_00
    {0x38f72c4759165f35ull, 'm', 'm', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_m_dirtycops_00
    {0x390cd50055ac909dull, 'f', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_touristbeachpop_mixed_mixed_low_00
    {0x3946bfa519d2aecfull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmfb_f_00
    {0x39f86f9767495ccfull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vnldr_m_02
    {0x3a0c8caa6d5f5243ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_facetat
    {0x3a978560bd62cde3ull, 'm', 'm', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // g_m_m_guardia_00
    {0x3b070ee77eacce7eull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_kc_policeambient_00
    {0x3b0b638338d40714ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_bouncerlow_00
    {0x3b24dd13cdc20208ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_mmghh_m_00
    {0x3b2c20b0bbf20ca6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzkkp_m_00
    {0x3b4627f083674794ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_house_m_00
    {0x3ba9dd0a3ac29af8ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_crmfl_f_00
    {0x3bdd2c3d7c29b394ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_m_01
    {0x3c19dc56336ca738ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_freddie
    {0x3c2017efacb4cbf7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_srs_ropes_m_00
    {0x3c3e8979e6dcf578ull, 'f', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_pg_firefighterstation_00
    {0x3c8873a0accdab46ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jimmy_de_santa
    {0x3cc27ad79a486c74ull, 'f', 'y', "young basketball player", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_f_y_aa_basketball_sport_mixed_mid_00
    {0x3dbf60e56e36f54aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_setup_f_00
    {0x3dd75de3f4412c17ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discobc_f_00
    {0x3def2922a3d1af6bull, 'f', 'x', "junkie", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_f_x_aa_junkie_mixed_mixed_low_00
    {0x3e0fb17676e56192ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_artim
    {0x3e2058c81faea6eeull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_f_01
    {0x3e23f87473452878ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_dockworker_00
    {0x3e66882a045e8fc4ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_tacticalheavy_00
    {0x3e6ff302939c5b29ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cnvst_f_00
    {0x3e7b2bd347f8ebc5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mommy
    {0x3ed64b00dadd7c1cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_crsea_m_01
    {0x3f4c2f4b2b42440aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atss_m_00
    {0x3f6f7ec69874889aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_merman
    {0x3fb9ae33aeab05feull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_motel_m_01
    {0x3fd396cfe1012ff6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_tortr_m_00
    {0x3fdca8bfd9f800aeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_navycombat_00
    {0x3fe601453841b7c1ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_bv_policeambient_00
    {0x40022e97995816f1ull, 'f', 'y', "young glamorous tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_y_aa_touristglam_sexy_heavy_mid_00
    {0x4079b93f4028c7ccull, 'm', 'x', "biker", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // cmp_clubh_m_00
    {0x40b008469fc51e25ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_wpnex_m_02
    {0x40b1153dd19cb3bdull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_policeboat_00
    {0x40be76d2b3922bdbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bledar
    {0x40c1646119c0134cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_plnsh_m_01
    {0x40e0e49a387fcabbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jacki
    {0x40f1169ccd744a82ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lx_policeboat_00
    {0x40fe93fd962b4633ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_gunnt_m_00
    {0x412877577e3d366full, 'm', 'm', "cigar lounge regular", {0, 0, 0, 0, 0, 70, 0, 0, 0, 0, 30, 0, 0, 0, 0}, false},  // g_m_m_fro_cigar_00
    {0x41333c635034c573ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ie_copsc_f_01
    {0x414f0d33d079086eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_beinf_f_00
    {0x416789c687bfc390ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_ricky_miller
    {0x41e894e623739f05ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_crsea_m_00
    {0x420981563abb7f00ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_pg_policeambient_00
    {0x42206f30c29992a9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_csout_m_00
    {0x422ee069b7bfea59ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_setup_m_01
    {0x424fc7f72d736dd8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_gasme_m_01
    {0x426320035851f59aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_santiago_lamora
    {0x42982bae400eb1f3ull, 'f', 'x', "scuba diver tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_scubaboat_mixed_mixed_mid_00
    {0x429cd9e5908f6c1eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_farmcw_m_00
    {0x42f8be656d5b90eaull, 'f', 'y', "young clubber", {0, 20, 0, 15, 0, 15, 0, 12, 0, 8, 30, 0, 0, 0, 0}, false},  // a_f_y_aa_nightlife_sexy_mixed_mid_00
    {0x43192bccfbd93d93ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, true},  // cs_farmer_wendy
    {0x4335fd49dda5620full, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_motocross_mixed_mixed_low_00
    {0x435ea93d343ceadfull, 'm', 'y', "young glamorous tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_touristglam_casual_mixed_mid_00
    {0x43824ac80c07459eull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gange_m_00
    {0x43aaf17438e2447full, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_policehelicopter_00
    {0x43be82f3f50760a9ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_veh_f_00
    {0x43cbdc1e597538c2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_meet_m_01
    {0x43dba4a6e89c7e24ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_m_02
    {0x44610319015bb278ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopoa_m_00
    {0x4494fd59d4e1545dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bkglf_m_00
    {0x44afa1663d7f14b7ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gange_m_01
    {0x44b2f41fddb4734bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_todd_bancroft
    {0x450218148a9e58b4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_gasfu_f_00
    {0x4533b272cac0c8ddull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_whale_m_01
    {0x4554dd7544d4916dull, 'm', 'x', "local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_activewear_sport_mixed_mid_00
    {0x45670cea19fc6effull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_barstaffevents_00
    {0x4567216bc80a8e04ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_setup_f_01
    {0x4568010501d960a9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_terro
    {0x45732f5a8e0266a2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secreprt_m_00
    {0x45786d24edab10d3ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_y_valet_svr
    {0x4587df88fa05e4bdull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_boaty_m_00
    {0x45bb0d6d02747cd5ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_tacticalheavy_00
    {0x45c68eff553e0e5bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_final_m_00
    {0x462ca4008ce9cb29ull, 'f', 'y', "young clubber", {0, 20, 0, 15, 0, 15, 0, 12, 0, 8, 30, 0, 0, 0, 0}, false},  // a_f_y_aa_nightlife_casual_mixed_mid_00
    {0x46a101ce3b499decull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mister_mangrove
    {0x46e8b15f0d8964e4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_couch_f_00
    {0x46f6aeb31bf1c3b7ull, 'f', 'y', "young sugar baby", {0, 25, 0, 15, 0, 0, 0, 10, 0, 5, 30, 0, 0, 15, 0}, false},  // a_f_y_aa_sugarbaby_nightlife_mixed_mid_00
    {0x4719b8722af79871ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mom_msevn_f_00
    {0x473b27cb891444acull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_yasmani_cabrera
    {0x47406721e06c575full, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_pollodiablostaff_00
    {0x4754418711b410c1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_club_vip_guest
    {0x47552309e06e00ebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_the_hitman
    {0x477907aefe9d4c6bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_homeslice_00
    {0x478d42b8b5df26ddull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_m_01
    {0x4795797cf0290574ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_delicafe_00
    {0x479c8a2eaccfea5bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_andrew_node
    {0x47a1c2f6ab0315fbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_dstrc_m_00
    {0x47d9a5dfd9a84b30ull, 'm', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_touristhipster_swim_mixed_mid_00
    {0x47dd661853aed69aull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_f_00
    {0x47f2958a688e9b31ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_tacticallight_00
    {0x48fa43a3052a9f80ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kl_policedispatch_00
    {0x49cbea11ecc603fcull, 'm', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_firefighteruniform_00
    {0x4a2710a23af0756aull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_towtruckdriver_00
    {0x4a492270ae764890ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_senvg_m_00
    {0x4a5fbdc56f8aae85ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_senvg_m_01
    {0x4a7b7af98f05be42ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_navycasual_00
    {0x4a7dc1c221686fa7ull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_delights_dj
    {0x4addbd80ba67dc48ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_psmug_m_03
    {0x4b486ac222dc169dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_deal_m_01
    {0x4b522058009a1277ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_red_f_00
    {0x4b5b3483dc519808ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tal_kb
    {0x4b70d0456ed3d8b5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_fshwh_m_01
    {0x4b7141805efb05e7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jaylah
    {0x4b9c1db5ee3feb6dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sdliv_m_01
    {0x4c705a0ab29a91ffull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tal_bu
    {0x4c7734f50820b5a9ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_airplanepilot_00
    {0x4c909e40c8cade71ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_skymr_m_00
    {0x4cb45e275795d02aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_liz_jackson
    {0x4cbcefed00b8e852ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_beau_carson
    {0x4cf4289e7bd2a4c3ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ie_copsc_f_00
    {0x4cf70d905763200full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_wildernessranger_00
    {0x4d592c1d0eee1699ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_bowl_m_00
    {0x4d637635a24cc87bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_cont_m_00
    {0x4d7dea5eacf496acull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_ufoara_m_01
    {0x4d9cdc8b58d9335cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_misjv_f_00
    {0x4e158a88df16bff4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_chase_m_00
    {0x4e3afe31326ef34full, 'm', 'y', "young glamorous tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_touristglam_casual_heavy_mid_00
    {0x4e466c41ccace496ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_ectsy_m_00
    {0x4eb0b1c3241d1c65ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_kidnp_f_00
    {0x4eb3aa449275443cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_drvai_f_00
    {0x4ef08e12f8e8ed44ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzys_m_00
    {0x4eff8227e51d8ce2ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_hotel_f_01
    {0x4f0306372e5cb13cull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_policeboat_00
    {0x4f33141a79ca42d0ull, 'f', 'o', "older local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_o_aa_activewear_casual_mixed_mid_00
    {0x4f6da47f8b6202afull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_qqint_m_00
    {0x4f7f22ed2a21d0a6ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_securityguardzoo_00
    {0x4fa07d230e619966ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_ammunationcity_00
    {0x4fe4325a8e0ee0a4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_elonzo
    {0x5005c24d8ba94635ull, 'm', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_firefighteruniform_00
    {0x501ad647ecb69ed3ull, 'f', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_touristbeachpop_mixed_mixed_high_00
    {0x506f93720e2547a7ull, 'f', 'o', "retiree", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_f_o_aa_retiree_swim_mixed_mid_00
    {0x50a55e5898ce0814ull, 'f', 'y', "young cyclist", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_cyclist_sport_mixed_mid_00
    {0x50b5a8eb25d02e2aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_confr_f_00
    {0x50c384ee3dd1d0f1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sdliv_m_00
    {0x51048e72e85eb5c5ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_securityguardwarehouse_00
    {0x514ac8cd0e5a255bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_marv_carpenter
    {0x51bb15fe764813b4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_nate_bozer
    {0x51cfbdc89c6ee592ull, 'm', 'x', "Vice City poser", {0, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0}, false},  // a_m_x_aa_vicecityphony_sports_mixed_mid_00
    {0x51e85dcde2e476a1ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lc_policedispatch_00
    {0x51ebb88a92dcc30full, 'm', 'x', "Vice City poser", {0, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0}, false},  // a_m_x_aa_vicecityphony_mixed_mixed_mid_00
    {0x5206b59d2760907aull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_marinastaff_00
    {0x522007f2e2d2e61dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jess
    {0x522bd429401b50a5ull, 'm', 'x', "gym regular", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_fitness_sport_xxl_mid_00
    {0x5247e96f232275f7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_frack_m_00
    {0x52740e2df968454cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_m_03
    {0x5398651fc7a6673aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_genpopfitness_sport_mixed_mid_00
    {0x53aea653dfa2c42eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bdcr_m_00
    {0x53fb6b1abce42cd5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secrevbcs_m_00
    {0x542fd00a22f3d6c9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_elklt_m_00
    {0x546cbe12770f487bull, 'f', 'x', "rural hippie", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_ruralhippie_casual_mixed_low_00
    {0x54a7776760096b0eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cflee_f_00
    {0x54b1b25874d9ba08ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_final_m_02
    {0x55ae3168add0c2f3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_prisoner_00
    {0x55b06df102948978ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_recrd_m_00
    {0x55b9b5d47c4eb428ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mlm_initi_f_00
    {0x55d97bb83a6a9710ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_marta_ruiz
    {0x560e0cc3c92dd4dbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_weedg_m_00
    {0x562f1c8b273bbe42ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_contractor_00
    {0x563d29919f47f5d6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mom_flip_m_00
    {0x56788e205efa6c5bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_enrique_romero
    {0x56a8ee4137f44345ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_cpris_m_00
    {0x56b067bc55b53e42ull, 'f', 'x', "dancer", {0, 25, 0, 15, 0, 15, 0, 10, 0, 0, 35, 0, 0, 0, 0}, false},  // s_f_x_pg_stripclubdancers_00
    {0x5727c08733a5c6bfull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_air_m_00
    {0x57574826dc83f523ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secrelm_m_00
    {0x5757c6d699712526ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_mud_m_00
    {0x5759723834db9660ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_isabella
    {0x57703b892e19bfb7ull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_mixed_mixed_mid_00
    {0x5780abbeb2542bd8ull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_tal_dj_bd
    {0x578e3969c3f1bc3aull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_securityguardprison_00
    {0x57c84bbc69a9b89dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_train_m_00
    {0x5811c7659f82fbabull, 'm', 'x', "hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_m_x_aa_hiphop_nightlife_mixed_mid_00
    {0x58130cfe9073cd8aull, 'f', 'x', "local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_activewear_casual_mixed_low_00
    {0x5829161bb0c5ba84ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_fhtc_m_00
    {0x5836d700cbd6421dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discowc_f_00
    {0x5847fd37cffc1e7bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discowmls_m_00
    {0x584eaea2d799d824ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_runthagauntlet
    {0x586c8b1bb91b4afbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discowc_m_00
    {0x5892d5a63a127541ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_htfsh_m_00
    {0x58efb07bafe2c2afull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secreiic_m_00
    {0x58f87c69c353258bull, 'm', 'm', "rich tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_m_aa_touristhigh_mixed_mixed_high_01
    {0x591031f2b70cc908ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_veh_m_01
    {0x595294e46b1f419dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_lc_salonparez_00
    {0x59d92c7037b22b6bull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lx_policeambient_00
    {0x59df09fc3436ab43ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_ambul_m_00
    {0x5a032ac00a486733ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_rncow_m_00
    {0x5a0b937478330903ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_tollboothattendant_00
    {0x5a2113153f27b547ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_cbo_cbint_f_00
    {0x5a95686321a9cff1ull, 'f', 'x', "beachgoer", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_beachpop_swim_mixed_low_00
    {0x5ae8da0669d7d532ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_miscv_f_00
    {0x5b74b48a9e1adc1aull, 'm', 'm', "sugar daddy", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_m_aa_sugardaddy_swim_mixed_high_01
    {0x5b7ec14ece8ed768ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopam_f_00
    {0x5b8abc5ec9bca199ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_promo_m_01
    {0x5bb467fe36740e23ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_barstaffmid_00
    {0x5c015ee1acd47d55ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_seed_m_00
    {0x5c112c5e731c43fbull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_dockworker_00
    {0x5c23677fdad9f94aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rafanavarro
    {0x5c2b66c1bc284e40ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bar_aviator2
    {0x5c5d85649d68d72eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_roman_olson
    {0x5caad4e2e9561012ull, 'm', 'o', "older local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_o_aa_activewear_casual_mixed_mid_00
    {0x5cd55589d7427c79ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_swamp_witch
    {0x5cfafd8af4307f63ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tyrone_havenall
    {0x5d040bc4a4cfce56ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_sam_billysgang
    {0x5d4cc92cff530693ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tub_drummer
    {0x5d695ad7fa3bd255ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_lavaughn
    {0x5db0041827fd10fcull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_smgrb_f_00
    {0x5dc67e7f9021223bull, 'm', 'm', "sugar daddy", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_m_aa_sugardaddy_swim_mixed_high_00
    {0x5dceb5806dea2ea4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_cmush_f_00
    {0x5dfecce57aa76f64ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_landscaperlow_00
    {0x5e0a58f9b87b072eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_junky_f_00
    {0x5e0f847d120df132ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atss_f_00
    {0x5e3ea50245dd7619ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vb_policebeach_00
    {0x5e5b9bf64bcab95cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_farmtr_m_01
    {0x5e6b0a22bddd3652ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_mall_m_00
    {0x5e8e3f07b8965f5aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cellerica_cassie
    {0x5eaa8db4e0d4c9ebull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ab_policeboat_00
    {0x5eb0c3d67a516c3full, 'm', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_touristbeachpop_mixed_mixed_mid_00
    {0x5ebd679a8f559a8bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_homeowner
    {0x5efd6b64796d1101ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_prolo_f_00
    {0x5f3ce8b799b5fdbdull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_policeambient_00
    {0x5f3d5c1835437ea1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_brjmp_m_00
    {0x5fa65951151d9bb9ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_farmcw_f_00
    {0x604bdcad272422b4ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_grlab_00
    {0x6074c52d4c3f1193ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dtft_m_00
    {0x607d06da3e308a2cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_nastydimez_roxyrashad
    {0x60a47591384a28a8ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_f_01
    {0x60c2ed33168ca0abull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_pricilla_pace
    {0x610648fa50cbb5fcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_veh_m_00
    {0x6134999300302880ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_emt_00
    {0x61477a5101a7e036ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mom_flip_f_00
    {0x617eecba11c2e76eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_stadm_f_01
    {0x61bedd75867f1d63ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_speedwaystaff_00
    {0x61dc03e7ffba9bc1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_chop_m_00
    {0x61f351f53519e605ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vnldr_m_00
    {0x61f8d47e6b79b4ddull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_carte_f_00
    {0x62052ce2a2e08b1cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tyrone_russo
    {0x62318d82e9889b89ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_skinny
    {0x62423e4dce036039ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzbp6_m_00
    {0x62800ec467a99c0bull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ie_copsc_m_01
    {0x6283ef6856e942b7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discoscdh_m_00
    {0x62c9fb89039f1429ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_lucia_dad
    {0x62f4988dc9e3215full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_yago_jimenez
    {0x63073d1ee4a0783aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_vicki
    {0x630e88bc4361aee4ull, 'f', 'y', "young basketball player", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_f_y_aa_basketball_casual_mixed_mid_00
    {0x637be496096cfbedull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_hack_m_02
    {0x63a9c050986d0f9bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_f_01
    {0x63ea2ff56e5369a3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_stpnt_m_00
    {0x641adc6a796205d2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_raid_m_01
    {0x6424aad2846a4ab1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_tail_m_00
    {0x643cbe8adddc9c02ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_percy
    {0x64d4af34f3195cb3ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_countryclubstaff_00
    {0x64f175afdb0e25adull, 'f', 'x', "redneck partier", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_partyredneck_mixed_mixed_mid_00
    {0x651fbaf84f5c265dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_party_m_01
    {0x657a97c1cde941bbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_kidnp_m_02
    {0x65aee5151df80c33ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_weedg_f_01
    {0x65bf4f2ba86246beull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_final_m_03
    {0x65bfb5a2a3e9f9f2ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_weedg_f_00
    {0x66390f6245f3279dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_hack_f_00
    {0x665aa07977360262ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_buck_wilder
    {0x6670e765613d7fd8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_exotc_m_00
    {0x66ec502f0bddff4bull, 'm', 'x', "Cuban local", {0, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0}, false},  // a_m_x_aa_genpopcuban_casual_mixed_mid_00
    {0x6708580c9390d55cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_raid_m_00
    {0x6711f5abd530e273ull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_swim_mixed_high_00
    {0x672dbb576a4c4fb0ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // sfh_taxi_m_00
    {0x677a912ea681af0dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_video_f_00
    {0x67bdb9cc6a2f38bdull, 'm', 'x', "dancer", {0, 25, 0, 15, 0, 15, 0, 10, 0, 0, 35, 0, 0, 0, 0}, true},  // cs_lucky_the_dancer
    {0x67cf0d212307cf19ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_mont_m_00
    {0x68402e88bee9f9b3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_dstrc_m_02
    {0x68db25f75050b20cull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_wpnex_00
    {0x68eb4cbe3033b00full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_theimmigrator
    {0x693d0f612e97a026ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_theo
    {0x6955e94595097d7cull, 'm', 'x', "mud park fan", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_mudpark_mixed_mixed_mid_00
    {0x69be63292f881387ull, 'm', 'o', "older sugar daddy", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_o_aa_sugardaddy_mixed_mixed_high_00
    {0x6a562fc9f3674628ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jose_bermudez
    {0x6a5a1e6a82d9b48cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_briana
    {0x6b3726ae056e0a24ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_bv_policedispatch_00
    {0x6b90ba9b7e0c8552ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_ship_m_00
    {0x6b9599b1bfd25c45ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_sam_the_bookie
    {0x6bafd28370729341ull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_localsexy_swim_athletic_mid_00
    {0x6bb3dd85903362c1ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vnldr_f_00
    {0x6bb5f1fb8aa75053ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_psmug_m_01
    {0x6bbc69228477c496ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pent_m_01
    {0x6bf4635cb7e301f1ull, 'm', 'y', "young clubber", {0, 20, 0, 15, 0, 15, 0, 12, 0, 8, 30, 0, 0, 0, 0}, false},  // a_m_y_aa_nightlife_sexy_mixed_mid_00
    {0x6c0884daf00c83f0ull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_tal_dj_sj
    {0x6c2387a40935ebeeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_kstsh_m_01
    {0x6c3f4b566e582890ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_kbos_colat_f_00
    {0x6c7f0abd02029174ull, 'f', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_genpoprural_casual_xxl_low_00
    {0x6cdd53b4f85a54fcull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_navypilot_00
    {0x6ce663e24ac111eaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_car_m_00
    {0x6d0a86f3fd67312eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bprfd_f_00
    {0x6d38ac5fa336cddaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cal_sister
    {0x6d7137fe5ba42a8bull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_lplsecurity_00
    {0x6db272cd165157faull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_localsexy_swim_athletic_mid_00
    {0x6dbea7e6647e3173ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_tacticallight_00
    {0x6e0832feaa94c591ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_final_f_00
    {0x6e0fa7570ce41cf6ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_concessionstaff_00
    {0x6e4eef2f33f41eebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_party_exassist
    {0x6ef4793c748a91feull, 'm', 'x', "rural hippie", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_ruralhippie_casual_mixed_low_00
    {0x6f1eb9300a003eccull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_kl_waitstaff_00
    {0x6f4a92e77592f563ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_genpop_casual_mixed_mid_00
    {0x6f78daf55b71a2a5ull, 'm', 'x', "cigar lounge regular", {0, 0, 0, 0, 0, 70, 0, 0, 0, 0, 30, 0, 0, 0, 0}, false},  // fro_cigar_m_00
    {0x6fbcd3781c5fd4d0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_manuel
    {0x6fbfb5b89a78d04aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_deal_intr_m_00
    {0x701b45ece9eef895ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discowmls_f_00
    {0x701ed448cb4ecae7ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_qqgym_f_00
    {0x704825b738d59ad6ull, 'm', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_m_m_m7mara_01
    {0x70832a2547cb17dcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_04
    {0x7091c561b3b84debull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_emmob_f_00
    {0x709ea845fc7b481cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hammerlady
    {0x70b312e416b5e7caull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_m_01
    {0x713815a915db4a0aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_local_swim_mixed_high_00
    {0x71458d0b04b43be6ull, 'f', 'x', "local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_activewear_sport_mixed_mid_00
    {0x719b973e3c6e8792ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_armoredtruckdriver_00
    {0x71a10020c10a07d7ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bkglf_f_00
    {0x71ac77a32783d779ull, 'f', 'x', "poor rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_genpoppoorrural_mixed_mixed_low_00
    {0x720d93db20b87b54ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_milkking_00
    {0x72203d01decd2655ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_valet_00
    {0x724abb11bf7f968full, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cashcity_00
    {0x72a06c0bfd1c27c8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discomdd_m_00
    {0x72c8f87830f72363ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_policebike_00
    {0x72e25a37e3ef3edbull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sepco_f_00
    {0x72ead4a78a790245ull, 'm', 'y', "young beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_touristbeachpop_sexy_mixed_mid_00
    {0x72ead83e260c5aceull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_wb_policedispatch_00
    {0x731e24246c145492ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzump4_m_00
    {0x732a84238d9c0e31ull, 'f', 'x', "biker", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // fro_bikbr_f_00
    {0x734f1ca9f10eb25cull, 'm', 'x', "swamp folk", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_swampfolk_casual_mixed_low_00
    {0x738d7dea1347ccc9ull, 'm', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_m_m_m7mara_00
    {0x73b662166763b2b3ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_carrentalstaff_00
    {0x73d7fffc4f4e5175ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_shopliquor_00
    {0x73daf6954737f08full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kd
    {0x73df05a56d04b93cull, 'm', 'x', "street racer", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // act_streetracer_m_00
    {0x73e2051847d2869aull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_postalworker_00
    {0x741252ef75311613ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hotel_playboy
    {0x74501e287a8c33daull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_marissa_tercio
    {0x7462bbdceb2b8c3bull, 'm', 'x', "medic", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_medicalstaff_00
    {0x74dc65cfc258be43ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_florencio
    {0x754e36bbf8553dc0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cpdwn_m_01
    {0x7568460e94089706ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_recrd_f_01
    {0x7570878593529a5eull, 'm', 'o', "older cyclist", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_o_aa_cyclist_sports_mixed_mid_00
    {0x7591e3692bc9a4f6ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bar_dancer
    {0x75a2b2ae3367d62dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_video_m_00
    {0x75ce4e623f15ffaaull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vrge_f_00
    {0x75f9b17c0f749033ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_heli_f_00
    {0x760d5222ad5900e4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_wheel_f_00
    {0x76596606902da9b0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_wyman
    {0x769a205c4c5bb6d8ull, 'm', 'o', "older Cuban local", {0, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0}, false},  // a_m_o_aa_genpopcuban_mixed_mixed_mid_00
    {0x76a541ab1fd878b1ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_pg_policeboat_00
    {0x76b312e007e2f9a3ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_ammunationrural_00
    {0x76c91ba0f5379a32ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_moses_watkins
    {0x76e2ff92f25766e0ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_boaty_f_00
    {0x76ea8fae9274d7cbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_emelda
    {0x76ef40ed37876c83ull, 'f', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lc_firefighteruniform_00
    {0x771f3f79d38015c0ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_kl_policeboat_00
    {0x7762b0cfe2ae1a4aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_goods_m_00
    {0x77914d6049c65520ull, 'm', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_firefighteruniform_00
    {0x77e7ccf7ec1c5915ull, 'm', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_pg_firefighterstation_00
    {0x7836282484c64b0bull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_aa_coastguardtacticallight_00
    {0x7836e06db44b1c9aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kent_paul
    {0x78b204605ba13d15ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_little_sal
    {0x78b26fde46360cd8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cal
    {0x78b503738907ce36ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_aussie
    {0x78c11a9ced47d7e7ull, 'm', 'x', "Vice City poser", {0, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0}, false},  // a_m_x_aa_vicecityphony_swim_mixed_high_00
    {0x78d1e25f1c82b437ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_armcr_m_00
    {0x7951168bccac48cbull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_steal_f_00
    {0x7993f6d07473025aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hector_bookie
    {0x79e5a5477516f1e9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_monalisa
    {0x7a0560e1931c1eceull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_securityguardbank_00
    {0x7a0c70b1a3894e98ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_narbr_00
    {0x7a3ed3a074933635ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_f_x_aa_mountainbiker_sport_mixed_mid_00
    {0x7a5e3452189c86d4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_kbos_plndate_m_00
    {0x7a6604249727b63full, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_casual_mixed_low_00
    {0x7a9f50487ff0af05ull, 'f', 'x', "homeless person", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_f_x_aa_vagrant_mixed_mixed_low_00
    {0x7ac80b661528f312ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bvgng_m_01
    {0x7af0df768fcc510full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopam_m_02
    {0x7aff3984cca84210ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_pain_m_00
    {0x7b01df1013d9f4d7ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vb_policebike_00
    {0x7b6474b7364132a1ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_countryclubstaff_00
    {0x7b8a22ffc29a1ce8ull, 'm', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_touristsexy_swim_athletic_mid_00
    {0x7b9d0ab8f5bbadb6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_pvcji_f_00
    {0x7bae1d69117fb259ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_frack_m_01
    {0x7bece0542858499bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_drequan
    {0x7c1609848ca49d85ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_coastguard_00
    {0x7c560de7dd8b77c6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_streetartist_casual_mixed_mid_00
    {0x7ca631fedd1f9b70ull, 'f', 'm', "rich tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_m_aa_touristhigh_mixed_mixed_high_00
    {0x7cc8680a85fb1341ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_pain_f_01
    {0x7d023dce2fe11e84ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_shopliquor_00
    {0x7d2042290c6283efull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vc_policehelicopter_00
    {0x7d475b7131a025b2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cerise
    {0x7d5c1964d94f2d9dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_abe_gonzales
    {0x7d70564446f028eeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stawc_m_00
    {0x7d88efd1d9bae4c3ull, 'f', 'o', "older party retiree", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_f_o_aa_retireeparty_mixed_mixed_mid_00
    {0x7da4536b8f2ec625ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vinfl_f_00
    {0x7db8fe3b891eef3aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dlsup_m_01
    {0x7dd2769e0dd4bb28ull, 'm', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_genpoprural_casual_xxl_low_00
    {0x7de4d648fdf99b44ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ctfal_f_00
    {0x7dedf9d2224f94bcull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_flrob_f_00
    {0x7e3a79ba6039c286ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_gloce_m_00
    {0x7e3b8d47f8ea0ad6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_safe_m_01
    {0x7ea8aa694f814919ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_duist_f_00
    {0x7eac36debe2a9a58ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_savon
    {0x7f842b0070d1575eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cellerica_jenna
    {0x7f9633a658ac8bddull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dcsha_f_00
    {0x7fba50c04a3641e6ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_factoryworker_00
    {0x7fc4f554eaf56172ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_danny
    {0x7fce5acd0ea927b3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kamal
    {0x800926d99158b7f9ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_tower_f_00
    {0x802a4242f58999e5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_raymond
    {0x8050969beb47098full, 'f', 'y', "young local out partying", {8, 24, 0, 0, 0, 15, 0, 15, 0, 8, 30, 0, 0, 0, 0}, false},  // a_f_y_aa_localnightlife_sexy_mixed_mid_00
    {0x805b0bb8d215893full, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vc_tacticallight_00
    {0x8083580507e1c55full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_drive_f_00
    {0x80a5a1f395cfdb51ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bones
    {0x80b1823f5edc2f1dull, 'm', 'x', "biker", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // fro_bikbr_m_00
    {0x80b8aa60ea616a12ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_deal_cook_f_00
    {0x80babf35ad895b46ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_tubed_m_00
    {0x80d3186fc1f96441ull, 'f', 'o', "older golfer", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_f_o_aa_golfer_sport_mixed_mid_00
    {0x81379303f4ecadd1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_omar_dawoud
    {0x81702ec607cce444ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_prolo_m_00
    {0x81ce3edd3871e0ccull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secresdr_m_00
    {0x81d06b37b96821f6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_catfish
    {0x81e6e48724090caaull, 'm', 'y', "young cyclist", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_cyclist_sport_mixed_mid_00
    {0x82021205ddf29e30ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_wake_f_00
    {0x827ff68130417cb7ull, 'f', 'o', "older local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_o_aa_local_swim_mixed_high_00
    {0x82c9b1297f82b78full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_alex
    {0x833a37c28af1c140ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_nancy_buchanan
    {0x8382622e13384057ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_zaria_luckett
    {0x83841568bf55451full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_00
    {0x83860f12266b03b3ull, 'm', 'o', "older party retiree", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_o_aa_retireeparty_swim_mixed_mid_00
    {0x838ac83caf02aab8ull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_swim_xxl_mid_00
    {0x838f6966ac81d9acull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_farmtr_m_00
    {0x83a3fd67bae4c21full, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // s_m_x_aa_clubdj_00
    {0x83b003ffe45ae0ecull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_tacobomb_00
    {0x83b2f7d66155d398ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_nastydimez_baelux
    {0x83b4f44060791698ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_whale_m_02
    {0x83d0a21e7ffbcd25ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vd_policebike_00
    {0x83f67ab793458094ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_donnie
    {0x83fb14932e6372dfull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ant_search_m_00
    {0x8423494b77e3a873ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_windw_m_01
    {0x843d186eca62b2bdull, 'm', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lx_firefighteruniform_00
    {0x84484aadb4cd7370ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_erin_henshaw
    {0x8459baf46429acddull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_dtchdt_m_01
    {0x84a9f662acae3344ull, 'm', 'x', "golfer", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_x_aa_golfer_sport_mixed_mid_00
    {0x84abac117236888eull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_barstaffmid_00
    {0x84e9de421499bfe0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_m_00
    {0x85021880e875827cull, 'f', 'o', "older local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_o_beach_00
    {0x852e7064e03c2d7full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cellerica_megan
    {0x853c8498cfc98b44ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_mstvl_m_00
    {0x8566220304c8bf4full, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_ammunationcity_00
    {0x857535fdf6753b1bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_industrialcleaner_00
    {0x85f69c3c3d65ac85ull, 'm', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_touristbeachpop_mixed_mixed_low_00
    {0x862a1f6fa33996dfull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_phil_jr
    {0x8642356c83ebfd34ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_ca_hairbyclair_00
    {0x8663b8e201a1154eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_genpopfitness_sport_mixed_mid_00
    {0x866af8fdd10eb866ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_sweat_juicy
    {0x866dfbb27ca03a36ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_abcc_f_00
    {0x86a6f8559532c11bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rita
    {0x86bd08492508956dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_bridgeoperator_00
    {0x86f6fd1d6950bf3dull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_casual_xxl_low_00
    {0x87013b30a1b9134eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_brjmp_f_00
    {0x8722b2ce665ebc7dull, 'm', 'y', "young local out partying", {8, 24, 0, 0, 0, 15, 0, 15, 0, 8, 30, 0, 0, 0, 0}, false},  // a_m_y_aa_localnightlife_sexy_mixed_mid_00
    {0x872a674d5464c840ull, 'f', 'o', "older tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_o_aa_tourist_swim_mixed_high_00
    {0x87e77bd9c80374f1ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_barstaff_00
    {0x87ea29ac39927278ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_house_m_01
    {0x8818463c6fcc6f56ull, 'f', 'y', "young sugar baby", {0, 25, 0, 15, 0, 0, 0, 10, 0, 5, 30, 0, 0, 15, 0}, false},  // a_f_y_aa_sugarbaby_swim_mixed_high_00
    {0x8845ac59a56697faull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rosella_gallo
    {0x885afd55813398d7ull, 'm', 'y', "young local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_localbeachpop_sexy_mixed_mid_00
    {0x887c9dc3c88b166bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_fwypr_f_00
    {0x887d7a6490884a6dull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lx_policehelicopter_00
    {0x888436b532df3dabull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cti_pil_rd_sh_m_00
    {0x88a5307e98ed8a22ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_party_f_00
    {0x897ce6170a400b5aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_pracq_m_00
    {0x89a3bc354dedf6d7ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_barstaffevents_00
    {0x89a812a4b73af802ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_gustavo_herrera
    {0x89a8c70fdd1586b4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dr_bill
    {0x89e2dcbe8c0dadb4ull, 'f', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_y_aa_touristhipster_swim_mixed_mid_00
    {0x8a2753ded23ea94cull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ex_discopa_m_00
    {0x8a44009e1f112be0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_the_president
    {0x8a569c76cedac478ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_priso_m_01
    {0x8a7a70e96c6f56a8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_andres_deleon
    {0x8a998955581eab95ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_m_00
    {0x8a9f9b5bab76d769ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzsubstn_f_00
    {0x8ac12558aa578492ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_m_04
    {0x8af7967d74b6ec24ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_fabien_larouche
    {0x8b157e303145396full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_capan_m_00
    {0x8b25fb11bca90835ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_stefanie
    {0x8b26cebe69d22564ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_indwg_00
    {0x8b334a8e4b5b476bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_genmech_00
    {0x8b7c3775d51ad4d4ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lx_policedispatch_00
    {0x8bf9e93f37b2bffcull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_pracq_f_00
    {0x8c0cfd2ad0fdac1aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discobws_m_00
    {0x8c3490ccb950faafull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rocky_chavez
    {0x8c373013bbe72793ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_hack_m_00
    {0x8c3d053e327ee8b6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_whale_f_01
    {0x8c57769d1d726e6bull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_swim_mixed_high_01
    {0x8c6841a3a768b1a7ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_kl_bartenderdive_00
    {0x8c762ed00ca880afull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_show_trailer_m_00
    {0x8c80750d8e0785fbull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_kstsh_f_01
    {0x8c9a413eef88147bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_deal_intr_f_00
    {0x8ccf7340478c1866ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_house_m_02
    {0x8cfeeb080b4bd49eull, 'f', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_y_aa_tourist_sexy_mixed_mid_00
    {0x8d0059be9fccf15bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_raid_m_02
    {0x8d09b19ac63a62beull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_tacobomb_00
    {0x8d0ab576048238d2ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vd_policeairport_00
    {0x8d0b2f138f034f19ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dcsha_m_00
    {0x8d3c013202ae605dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dr_ray_dangelo
    {0x8d5daf70f32cac46ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_erjon
    {0x8d6042705e8add98ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_fabi
    {0x8d8ead865b4f77adull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jeff
    {0x8de56b2d29567a40ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bchar_f_00
    {0x8e4760dd33985e3bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_tower_m_00
    {0x8e62d2355b0825ddull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rhonda
    {0x8e717f7a58c010ddull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_gasstation_00
    {0x8eaf250247f58274ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_final_f_00
    {0x8eb4dcf5d5e5a2d4ull, 'f', 'x', "medic", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_medicalstaff_00
    {0x8ef3a63a7e90e66bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_final_m_00
    {0x8f1dd017599745f8ull, 'f', 'x', "golfer", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_f_x_aa_golfer_sport_mixed_mid_00
    {0x8f229052dc6956c0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_santino
    {0x8f452476fe52d30eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_papa_audacity
    {0x8f6a1469be022710ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_steal_m_01
    {0x8fb6208759584c7bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_fshsk_m_00
    {0x9011e026190e714dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hank
    {0x903978ed51a7b94aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_emt_00
    {0x904420c1b464f48bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_deal_m_02
    {0x905a787467808668ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vc_policedispatch_00
    {0x905bf737b7e5595cull, 'f', 'o', "older local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_o_kl_genpop_casual_mixed_mid_00
    {0x909b55a2813e2660ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gange_m_02
    {0x90a55e1121323549ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_burgershotstaff_00
    {0x90b771b1bb150a22ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_kl_barnaclebeauties_00
    {0x90c2e5675897ee6aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_joe_lannuzzi
    {0x90fa3d768d81e7a5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_prisoner_00
    {0x9105b3ecc14c7a49ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_boat_m_01
    {0x9127092e4dcf62bdull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cpdwn_f_01
    {0x913977d9fa7b59d3ull, 'f', 'x', "street racer", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // act_streetracer_f_00
    {0x913a9212021447f4ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_dog_f_00
    {0x9185302d97117259ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_helis_m_01
    {0x91c022b6a00aaf95ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_wax
    {0x91d8f38c82134e06ull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_nightlife_mixed_mid_00
    {0x91e16afb10db2c21ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_m_x_aa_yoga_sport_mixed_mid_00
    {0x91f82902becb0ec1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_geoca_m_00
    {0x91fc276e16a9dffeull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_bank_f_00
    {0x92279ad0cdcf18f0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_chart_bestman
    {0x925d0fe954abf111ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_janice
    {0x925d360d065418e6ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_barbw_m_00
    {0x92aba6286107901bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bprfd_m_00
    {0x92c207aadd3f8994ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_constructionsupervisor_00
    {0x92d5c4edf3f8ddffull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // cmp_kdock_m_00
    {0x930b25cfe2bd89f4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_abcc_m_00
    {0x932b9be7de2f92f8ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_cmush_00
    {0x932f1943f1af2247ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_pisswasser_nein
    {0x937b49e4afc23440ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_postalworker_00
    {0x93953b7a07999c07ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bush
    {0x939e9a80fe0701d5ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_constructionworker_00
    {0x93c2cf3838498dd7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_valentina
    {0x94158a5f6b0c450aull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vb_policedispatch_00
    {0x942f5bde1f19e3b2ull, 'm', 'x', "dancer", {0, 25, 0, 15, 0, 15, 0, 10, 0, 0, 35, 0, 0, 0, 0}, false},  // s_m_x_pg_stripclubdelights_00
    {0x9485dd49319bb74eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preg_m_00
    {0x94d07ef2a436a0d3ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_kc_policeboat_00
    {0x94dcecf6f2c39175ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_cbo_cbint_m_00
    {0x952f16f0ed47b320ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_air_m_01
    {0x95460bfdb3907738ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mandy
    {0x956215e36c951294ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_f_01
    {0x9582c851824e8b03ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmfn_m_00
    {0x95b5ea049863cc93ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_policeambient_00
    {0x95c725d61df3f66eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_smglr_rp_m_00
    {0x95fde9269319160eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_raina_koleva
    {0x95ff1a05c73046ddull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_stpnt_f_00
    {0x96146f1ca3588219ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_pg_tacticallight_00
    {0x96160cdf67b350c7ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_finale_f_00
    {0x964e50d3f75b1144ull, 'm', 'x', "trailer park local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_trailerpark_mixed_mixed_low_00
    {0x96826311fb061b98ull, 'm', 'o', "older tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_o_aa_tourist_mixed_mixed_high_00
    {0x969b69a3803be5d5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_dlr_miss_m_00
    {0x96aeeb0e8e7ce5daull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_06
    {0x96bedfa6ae284ec0ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discofph_f_00
    {0x96d3ea1d9b866484ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kenny_brewster
    {0x96d92d9f2d39d637ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, true},  // cs_delights_bouncer
    {0x9739bbf778300c33ull, 'f', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_f_m_polillanegra_00
    {0x9754416bd170e706ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discohec_m_00
    {0x9755a3bdc701f7e5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hitka_m_00
    {0x9778d5251724f0bcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dunk
    {0x979140b54d3c357bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_chester_fuller
    {0x97b29587d12d92b3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmff_m_00
    {0x97b7f23250c42101ull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_mixed_mixed_mid_00
    {0x97eb860b08d7bfb4ull, 'm', 'x', "dancer", {0, 25, 0, 15, 0, 15, 0, 10, 0, 0, 35, 0, 0, 0, 0}, true},  // cs_lance_the_dancer
    {0x97f4c106ab5b1510ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sraid_f_00
    {0x981af9cdff8a08ecull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_hotel_m_00
    {0x9824348c99da94e6ull, 'f', 'o', "older tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_o_aa_tourist_mixed_mixed_high_00
    {0x9848b1fdd0fe7391ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cameron
    {0x9857fcfdfca31e67ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bdcs_f_00
    {0x98ad9a7a7085244dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_drvai_m_03
    {0x98de1b2a94c0e721ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_bv_policeambient_00
    {0x98fa314751ee7262ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_utilitiesworker_00
    {0x993bec8441505093ull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_swim_xxl_mid_00
    {0x99582c974d63c7ffull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_tail_f_00
    {0x9991f9d58f9087e5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_cmush_m_00
    {0x99aab817c549b47eull, 'm', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_m_m_polillanegra_01
    {0x9a134ef7ec23c73dull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_carrentalstaff_00
    {0x9a306ffb64689e1cull, 'f', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_nkdjn_f_00
    {0x9a333d5768fb5c72ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_duit_f_00
    {0x9a3a5aaaee35d3e4ull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_genpop_casual_mixed_mid_00
    {0x9a48388b0ad1e29full, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_pg_policeambient_00
    {0x9a81fc5197334865ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_benicio_banda
    {0x9a95d7105a5d48beull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_wb_oomph_00
    {0x9ab9e1869df41f17ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_peeweesstaff_00
    {0x9b6f23983acbef8aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_parkranger_00
    {0x9b8f59e159d086e2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_heli_m_00
    {0x9c18ac3738b41760ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cal_brother_in_law
    {0x9c4cb8d0c37fe3ebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_nttul_m_00
    {0x9c8c5835212dc12cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_final_f_01
    {0x9cba6e69c5500518ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_beelzebub
    {0x9cdafed8c987ad1aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dlsup_m_00
    {0x9d23a0d3048b6bdeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_statewide_attorney
    {0x9d736b0edabbe761ull, 'f', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_mc_firefighteruniform_00
    {0x9de38decc32b59deull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_csout_f_00
    {0x9df406f147147eedull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ca_policeboat_00
    {0x9e284887cdd94a13ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_marcel
    {0x9e6ea7cb5629a1d7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_brian_bradley
    {0x9ea3a210dd6265c4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discofph_m_00
    {0x9ed6411f7fd02bebull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_pvcjt_f_00
    {0x9ed89142ac2a8831ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_dstrc_f_01
    {0x9efd162ba8f1b7bdull, 'f', 'x', "poor rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_genpoppoorrural_mixed_mixed_low_02
    {0x9f1ea99d70037edbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dealergoon_milton
    {0x9fc8a0398122a316ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_donatello_lambrini
    {0x9fe46b49f4d9a5eaull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ca_policedispatch_00
    {0x9fee90ccbca7676full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discodap_f_00
    {0xa052d2259198b40dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_highc_m_00
    {0xa09a5736adfbf1ccull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_francisco_delgado
    {0xa1049361f5e5884cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_beefslap
    {0xa143d8fb75a69473ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_barstaffthevault_00
    {0xa1695aa4ec0b92fcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_frankswaffles_00
    {0xa1868f96fc079522ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_safe_m_00
    {0xa1a263a42f6a532bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_indwg_f_00
    {0xa1cb1f3b634536daull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_vanessa
    {0xa1e0ca1796094e61ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_firewitch
    {0xa20bfada649f3d76ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_fastfoodmarbles_00
    {0xa2102bf0222cbd53ull, 'm', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_firefighteruniform_00
    {0xa27c3730945b0c1cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kenton_rees
    {0xa2ba3ccb97f41210ull, 'f', 'x', "Cuban local", {0, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0}, false},  // a_f_x_aa_genpopcuban_casual_mixed_mid_00
    {0xa2efdcfd54060a34ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_yachtwear_mixed_mixed_mid_00
    {0xa35bfbd9cb671011ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_promo_m_00
    {0xa35fa194c4f0eb23ull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_dj_sj_manager
    {0xa3747638cb2db98bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_vypertec
    {0xa38e21aa50d345faull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_indwg_m_00
    {0xa3c66d204feb8cceull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_boat_m_02
    {0xa3d02cb148cf18edull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_drghs_m_00
    {0xa3d120e91264c899ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_driverbus_00
    {0xa408011b02b9eb48ull, 'm', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_genpoprural_mixed_mixed_low_00
    {0xa45c139d0e20b0beull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_bank_f_00
    {0xa49b6fa4011a1447ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discohs_m_00
    {0xa4a95d087fc214c7ull, 'm', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_tourist_swim_xxl_low_00
    {0xa4c56bec88263a0full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_wesley_simmons
    {0xa51c09b92e9a7b53ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ha_m_00
    {0xa5624d7f943bf2d0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_parkranger_00
    {0xa5899e852304550dull, 'm', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_touristeuro_nightlife_mixed_mid_00
    {0xa5b9a5c87728ccf3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_flrob_m_01
    {0xa5c6c593a42daaecull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_allam_m_00
    {0xa65039ed20da1f1full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_junky_f_01
    {0xa6550a5a14687e6cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sraid_m_00
    {0xa69af63ad4c9131cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_show_links_f_00
    {0xa6d8f1dbccb273f3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_mall_f_00
    {0xa6ffe863ff226dffull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_local_swim_mixed_mid_00
    {0xa713d53436df05afull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_chase_f_02
    {0xa7424d94da17ba53ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_levi
    {0xa742d56542b22aeaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bud
    {0xa7612a347c55134dull, 'm', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_m_m_polillanegra_02
    {0xa7832c67cbfb22deull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_ernesto
    {0xa818def90575e389ull, 'm', 'm', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_m_dirtycops_01
    {0xa84ff3d425ab7d4eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_rmdppk_f_00
    {0xa88970abd6230a33ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_burgershotstaff_00
    {0xa8c8f280c3e37979ull, 'f', 'x', "poor rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_genpoppoorrural_mixed_mixed_low_01
    {0xa902c049b4973b6dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_priso_f_00
    {0xa918fa617eda31caull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_evi_m_00
    {0xa91c77914ab32d95ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_bv_abetteryousalon_00
    {0xa98a24f8dc56d55aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discoti_f_00
    {0xa99f4b3784debde5ull, 'f', 'o', "older party retiree", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_f_o_aa_retireeparty_swim_mixed_mid_00
    {0xaa0dc366ef7fdbedull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_pollodiablostaff_00
    {0xaaa57107b06873dcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_m_02
    {0xaab687c6c46cbb55ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_bartenderdive_00
    {0xaade160e72b219a9ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_driverprivate_00
    {0xaae2b7d694a2eb9aull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_sanitationworker_00
    {0xab56d0ef8532666bull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_streetartist_casual_mixed_mid_00
    {0xab72526c1c8e2ff1ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_foodtruckstaff_00
    {0xab8df6c27b09eb9bull, 'm', 'o', "older golfer", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_o_aa_golfer_sport_mixed_mid_00
    {0xabe2fe64fd0ac83full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_calss_f_00
    {0xabf1e9208e7f21eaull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_pg_policedispatch_00
    {0xac206f21e169c079ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lx_tacticalheavy_00
    {0xac322d97811b1901ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mia_caminos
    {0xac4baf73c30f4990ull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_swim_mixed_high_00
    {0xac4f704f4b7536b6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_gasme_f_00
    {0xac60c214edb55ab7ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_cmp_ectsy_00
    {0xac97adedd3e53f90ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_barstaffformal_00
    {0xacdd9a6f90ab10b2ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_house_f_00
    {0xad4901e0e1ab2476ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_sanitationworker_00
    {0xad5be9b442ad77aaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discochh_m_00
    {0xad6a3720c20eb28aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stawc_f_00
    {0xade050e762d86b26ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_m_02
    {0xae2ac2cb927fd4baull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_03
    {0xae4accbf83946854ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_castro
    {0xae8efc7cf1696e72ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ant_search_f_00
    {0xaec5db22dadb208dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_douche
    {0xaf5f9c9eb910f948ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_safeh_m_00
    {0xaf9aec68fb944609ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_recrd_m_01
    {0xafde1793a9299160ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_card_f_00
    {0xb001f38d66ab8ed2ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_party_f_00
    {0xb01447d8170e59a6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_drone_f_00
    {0xb0c91b609ad453a2ull, 'f', 'x', "local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_localbeachpop_mixed_mixed_mid_01
    {0xb0ce614af710cc76ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_drvai_m_01
    {0xb1468c275b3aa945ull, 'm', 'o', "retiree", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_o_aa_retiree_swim_mixed_mid_00
    {0xb16cfc6294dbbbdcull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vc_policebike_00
    {0xb18c7dfa250214b5ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_genpop_casual_mixed_low_00
    {0xb197486ab760eb5dull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_raver_nightlife_mixed_mid_00
    {0xb1b93ca03ce68617ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_rager_f_00
    {0xb1bd6655aaf7608dull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_airboatdriver_00
    {0xb1cc8e679726d1d5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_helis_m_00
    {0xb1d51ea9efc621d6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_lgtow_f_00
    {0xb1f37f6da0f3b21dull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, true},  // cs_pilot_pete
    {0xb22b015c4edeaa90ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_dtchdt_m_03
    {0xb25c3f9991c8314cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_beach_m_01
    {0xb2625e3d818fdb7aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_card_m_00
    {0xb26401e5d74a3eafull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_m_myways_00
    {0xb2883d6fed9568b5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_buddy_krever
    {0xb2c8eebb939debcbull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_esctm_f_00
    {0xb2e0d4ce7c575834ull, 'm', 'y', "young local out partying", {8, 24, 0, 0, 0, 15, 0, 15, 0, 8, 30, 0, 0, 0, 0}, false},  // a_m_y_aa_localnightlife_casual_mixed_mid_00
    {0xb2eb61c593f18b96ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discosc_m_00
    {0xb35eb2f9b8ac2dd7ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_driverferry_00
    {0xb39a608110a56c9dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_pete_galecki
    {0xb3bdccc1b8a9b48dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discowdc_m_00
    {0xb42a05c22f1bc892ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kent_andrews
    {0xb46a7a512aec747bull, 'm', 'y', "young basketball player", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_m_y_aa_basketball_casual_mixed_mid_00
    {0xb4cab6eb0b0bf86full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_mont_f_00
    {0xb4cf8f8e15a66567ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_ccart_m_02
    {0xb4dd40f6eed09579ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vrbow_m_00
    {0xb4f612524ed9e2fbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tal_sr
    {0xb50191644b7b9c66ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_yards_f_00
    {0xb50ecc15b661fde5ull, 'm', 'x', "hiker", {0, 60, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 0, 20}, false},  // a_m_x_aa_hiker_casual_mixed_mid_00
    {0xb530f1d8bea1bb96ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_felipe
    {0xb54cfc21abea6939ull, 'f', 'y', "young hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_f_y_aa_hiphopbeachparty_mixed_mixed_mid_00
    {0xb5a96d024591467aull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_barbw_f_00
    {0xb5b217768f8f56f3ull, 'f', 'o', "older cyclist", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_o_aa_cyclist_sports_mixed_mid_00
    {0xb6171446a59a68cfull, 'f', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_touristbeachpop_sexy_mixed_high_00
    {0xb626fc185e068812ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_lc_policedispatch_00
    {0xb674a8928057eb95ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ant_chase_m_00
    {0xb67aa9fce8684750ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discocce_m_00
    {0xb6806f3d41b7a7d7ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_mud_f_00
    {0xb6912a80ed6c91a8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_brian_heder
    {0xb6b7e5184cb63070ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_genmech_00
    {0xb6cc503e51e60839ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ab_policeboat_00
    {0xb6d70eea128e5801ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmcr_f_00
    {0xb7053a15ada1bb1cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_eland_m_00
    {0xb71ca950f8eadfe5ull, 'm', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_m_m_polillanegra_00
    {0xb733b72d57717a7dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_snach_f_00
    {0xb747753b2fbf1328ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_ha_sarasunisexsalon_00
    {0xb761c4bfcfc30751ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_hankswafflesstaff_00
    {0xb7cd71d6f105bc8bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discodbj_m_00
    {0xb7d25d2225b03636ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_ambul_f_00
    {0xb819506b9d465953ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bvgng_m_00
    {0xb8765c7261fd163cull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_kl_bartenderdive_00
    {0xb91c290c0213096aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_breed_m_00
    {0xb946cb1ae368e75full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tal_sk
    {0xb999bb9d2c643a0aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_plnsh_m_00
    {0xb9cdb626b6a79196ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sraig_m_00
    {0xba44dc4f5f1521faull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_gasme_m_00
    {0xbab0930b4c6a7a9full, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_csagg_f_00
    {0xbad2d44a1c5b52fbull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_tacticalheavy_00
    {0xbaf0e8538c7162d7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_pvcji_m_00
    {0xbb49149e2d33cde9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_fire_marshal
    {0xbb8132d80f85861bull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_dj_tipdollaz
    {0xbba046fdcec04228ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_secrevbcs_f_00
    {0xbbd7e06e44240521ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_heli_m_01
    {0xbbd9965f4b08d526ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_emvdl_m_00
    {0xbbfe50e13f9082d8ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_foodtruckstaff_00
    {0xbc385c3d47ec9e43ull, 'm', 'x', "rural local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_genpoprural_mixed_mixed_mid_00
    {0xbc50b64d025b33b9ull, 'm', 'm', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // g_m_m_san4san_00
    {0xbc5f27fd146c4dc7ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ws_policedispatch_00
    {0xbc9ff63ece77db3cull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_koltandassoc_00
    {0xbcb8f8367c809d7cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_drone_m_00
    {0xbcedf014f9911539ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_frwyc_m_00
    {0xbd1df3b1dc9f99dfull, 'f', 'x', "city redneck", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_urbanredneck_mixed_mixed_mid_00
    {0xbd770653856867a6ull, 'f', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_f_m_cashcity_00
    {0xbdee4efc1db696c3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sraig_f_01
    {0xbe0e030ec8520e5bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bshu_m_00
    {0xbe1a87b5ef38f084ull, 'm', 'o', "older sugar daddy", {0, 35, 0, 0, 0, 0, 0, 0, 10, 0, 0, 35, 10, 10, 0}, false},  // a_m_o_aa_sugardaddy_mixed_mixed_high_01
    {0xbe3dfbe5e49a3b8dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_chuck
    {0xbe4befbba7be8a4dull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_aa_coastguardtacticalheavy_00
    {0xbe7c7b9e1e252986ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_wheel_m_02
    {0xbe8fa79d76689f6eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_intro_m_00
    {0xbeefac33c99289ebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_golfc_m_00
    {0xbf0232e4e1cd05a2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_coa_ship_m_01
    {0xbf04fbbf79ebca44ull, 'f', 'x', "swamp folk", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_swampfolk_casual_mixed_low_00
    {0xbf0d36f6d7dfac0eull, 'f', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_y_aa_touristsexy_swim_mixed_mid_00
    {0xbf16595f51750238ull, 'f', 'x', "shopper", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_shopping_mixed_mixed_high_00
    {0xbf32dcca315a132bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ccrash_m_00
    {0xbf64d6e3a921818cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_rob_kill_m_00
    {0xbfd119ed676ed92eull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vd_policeboat_00
    {0xbfe4168cb8dbb03aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cflee_m_00
    {0xc0052bc7ec88c1b7ull, 'm', 'o', "older tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_o_aa_tourist_swim_mixed_mid_00
    {0xc085cb203a733442ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_fshwh_m_00
    {0xc09af8aaf390c022ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discobds_m_00
    {0xc0e7588f4ebec5f4ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, true},  // cs_farmer_ronny
    {0xc0ed7eab497830c5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_hack_m_01
    {0xc105a9b524332d44ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_qqclb_m_00
    {0xc109b0fcfa934ae2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kat
    {0xc10b46c5b409c8e8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_polcc_m_00
    {0xc111a678578577f5ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sraig_f_00
    {0xc1719acf71254022ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_carter_abbott
    {0xc2102a73ea3491b8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cullen
    {0xc2a2c04e6113020aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_wrkvn_m_00
    {0xc2bdc94330ba6e27ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dook
    {0xc2d306291c134b23ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stveh_m_00
    {0xc344fdf0550b8b3full, 'f', 'x', "local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_localbeachpop_mixed_mixed_mid_00
    {0xc35f8c717744ae7dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cacoo_m_00
    {0xc3710a826b814ad4ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lc_policeambient_00
    {0xc4aa8b6059675c16ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_chaceysstaff_00
    {0xc4df90dc87ac677aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cti_pil_rd_bug_m_01
    {0xc4ea666d0ed24750ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_yvonne
    {0xc5845f6cf45af059ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_carte_m_01
    {0xc5940faf79b960aeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // css_surcrd_m_00
    {0xc5d1fa60ff5a277full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_herbert_watson
    {0xc6781efa67d2dae7ull, 'm', 'm', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // g_m_m_kingfishers_00
    {0xc68476a4c53299ddull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ca_tacticallight_00
    {0xc6b3819144cf441aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_ccart_m_01
    {0xc747243256d86381ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_gloce_f_00
    {0xc79ae1f145545d59ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_m_00
    {0xc7b77bd15cc17384ull, 'm', 'x', "trailer park local", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_trailerpark_casual_xxl_low_00
    {0xc8538559f8982463ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_elklt_m_01
    {0xc85909fc49b1a5e2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_alderneyjoes_00
    {0xc8a72fcb66182b48ull, 'm', 'x', "local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_localbeachpop_mixed_mixed_mid_01
    {0xc8ad120985b78ed9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jasir
    {0xc8d89107f709de03ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_drgkp_m_00
    {0xc93af4b7f6c5eaa2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_stadm_m_01
    {0xc943394e40491572ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_chart_friend
    {0xc98208540e810abaull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_lc_policeboat_00
    {0xc9866b9abc6a1b35ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_f_01
    {0xc9aae11315f59002ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kevin_kueh
    {0xc9b193de7f0a1f9bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_plnsh_f_00
    {0xca04d6626d0c1ca0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_steal_m_02
    {0xca13a87a245a1c1cull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preg_f_00
    {0xca39e7145c2ec584ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hotelwoman
    {0xca3b876e3426b423ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_dstrc_f_00
    {0xcb47b2d85b65c0b5ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_cleaner_00
    {0xcb497456903293deull, 'm', 'x', "hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_m_x_aa_hiphop_casual_mixed_mid_00
    {0xcbc4cf5546473906ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_grlab_m_00
    {0xcbd110687addd62dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_wake_m_00
    {0xcbf875a922b7519aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_wheel_m_00
    {0xcc09d3cf6f1c066eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_promo_f_01
    {0xcc12cb6f1bf64ee7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mangrove_hunter
    {0xcc38ad0c92573775ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_abufo_f_00
    {0xcc485e52964117ddull, 'f', 'y', "young local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_localbeachpop_sexy_mixed_mid_00
    {0xcc812085a6ee9c11ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_fshwh_m_02
    {0xcca00a502d233f2eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_tourp_m_00
    {0xccb1f503570b86ffull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_nttul_m_01
    {0xccc9f72eb8f17fbeull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_sparky
    {0xccffc6ca24ec3de3ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_ricky_billysgang
    {0xcd310ba7b5c219b3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_genpop_mixed_mixed_mid_02
    {0xcd43f95909c75ebeull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_kc_policedispatch_00
    {0xcd6de0990eee91c2ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ha_policedispatch_00
    {0xcd864c35500378e9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_trapf_m_00
    {0xcd8e7e03bac7d5abull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_cahld_m_00
    {0xcddd32ee706d9886ull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_clubgay_nightlife_mixed_mid_00
    {0xcde2077f65e4a194ull, 'm', 'x', "local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_activewear_casual_mixed_mid_00
    {0xcde8de02c10f3125ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bar_aviator4
    {0xce2c08b13d84309full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_parole_officer
    {0xceb6a4f38c4b2053ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_joey
    {0xcee9dee5fdfc9f69ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discobc_m_00
    {0xcefab46ab92d8adcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_lgtow_m_00
    {0xcefefb31c86b4c05ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stahk_m_00
    {0xcf9cc035c9b9a855ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_wpnex_m_01
    {0xcfdbe1df40bde2b4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bdcw_m_01
    {0xd027d319de687bdcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_recru_m_00
    {0xd02ddecb51e0265dull, 'f', 'y', "young sugar baby", {0, 25, 0, 15, 0, 0, 0, 10, 0, 5, 30, 0, 0, 15, 0}, false},  // a_f_y_aa_sugarbaby_sports_mixed_mid_00
    {0xd0416e71775a976dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_scooterbros_00
    {0xd0bd2689fb60cc6eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cellerica_natalie
    {0xd13b84fea300d58aull, 'm', 'x', "tweaker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_m_x_aa_tweaker_mixed_mixed_low_00
    {0xd14b0db73b728ff9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bnkrg_m_01
    {0xd15ad83ee428e0aaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_lc_salonperez_00
    {0xd16de7d905873dfbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzepc_m_00
    {0xd1bdd587d901b9c0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_emilio_rayos
    {0xd224e0da84676162ull, 'm', 'x', "city redneck", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_urbanredneck_mixed_mixed_mid_00
    {0xd2820169e9a132e2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_landscaper_00
    {0xd2af71d538a168e3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_kbos_colat_m_00
    {0xd2be373aeca72031ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dwnply
    {0xd2f83915ad01655eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_pvcjt_m_00
    {0xd3263019b60a28d1ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, true},  // cs_ej_billysgang
    {0xd3526c0b063c80e6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_carte_m_00
    {0xd37303220d88ba9full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_alvan_west
    {0xd3993191eab01790ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_vinny_capsik
    {0xd40a8807acd40bb6ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ca_tacticalheavy_00
    {0xd4a5cf32f5da6cf6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_driby_m_00
    {0xd4a62cdcf2e7c6beull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cti_pil_rd_sh_m_01
    {0xd4cb29af7a2c9401ull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_nightlife_mixed_mid_00
    {0xd4fa421c0848e9bfull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_pg_stripclubbarstaff_00
    {0xd507b1e6ed90a635ull, 'f', 'm', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // g_f_m_guardia_00
    {0xd52b14ab471f5eb6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kai
    {0xd53cecf0a5740001ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_psmug_f_00
    {0xd53d8a39d635e5d3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_pain_f_00
    {0xd603433a786c5d05ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_m_01
    {0xd61ed6080ca0d512ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_safe_f_00
    {0xd65ce02a47b24b92ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ca_policeboat_00
    {0xd6883f2119d3cf93ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_billy
    {0xd69b14668e2b5676ull, 'm', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_coastguardboat_00
    {0xd6adaa37e2ad4770ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_car_f_00
    {0xd7138b58d997bdb9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mam_matthews
    {0xd715e9b8c84bde81ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_factoryworker_00
    {0xd7514b926f90f07dull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vc_policedispatch_00
    {0xd76b8c486afe330full, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_mc_policeambient_00
    {0xd7bad4e7696dad03ull, 'm', 'x', "mud park fan", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_m_x_aa_mudpark_casual_heavy_mid_00
    {0xd7bef0bf9aedc957ull, 'f', 'x', "hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_f_x_aa_hiphop_nightlife_mixed_mid_00
    {0xd7bf15aed3c49596ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mlm_wrhs_f_00
    {0xd7dd2c6b7050a157ull, 'm', 'x', "DJ", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ex_discodjs_m_00
    {0xd84181987460f446ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzmba2_m_00
    {0xd8455942fceb3a27ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_delicafe_00
    {0xd8731427ebeae732ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hotel_widow
    {0xd8ab84d6e479a62aull, 'm', 'x', "shopper", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_shopping_mixed_mixed_high_00
    {0xd8f3ec77eada47aaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_party_m_02
    {0xd958ff6a147a4dfcull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_bv_policedispatch_00
    {0xd99ac7a43c444d8bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bodis_m_00
    {0xd9a837f1d496ec8bull, 'm', 'y', "young tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_y_aa_tourist_sexy_mixed_mid_00
    {0xd9a99f4f74076035ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_industrialcleaner_00
    {0xd9cb08ecf7fe323dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_drghs_m_01
    {0xda23469a7cd6714bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bailey_moore
    {0xda3336ef848a0898ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pent_m_00
    {0xda38b803052ade88ull, 'f', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_y_aa_streetwear_casual_mixed_mid_00
    {0xda3d607f0cd55424ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_linda
    {0xda412f9f920173bcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bret_vogel
    {0xda4ff801c1b908e3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_intro_f_00
    {0xda51d9d76a9c8cb1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dave
    {0xda68475276cc1fa5ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_stick_f_00
    {0xdaac0ef73e8c7ce7ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_pg_policeboat_00
    {0xdab425207bd86202ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_f_02
    {0xdb2b16ea614df668ull, 'm', 'm', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // g_m_m_fap_00
    {0xdb5b5948a15deceaull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_darianna
    {0xdb9c4e8b79f22e6bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_atmfc_f_00
    {0xdbb5e401898cc583ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_kstsh_m_00
    {0xdbfc2460814dc9daull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_preci_m_01
    {0xdc05a04bc981f1f5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_pooch
    {0xdc81117a423193d2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_noah
    {0xdc878cbed95a646dull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_goods_f_00
    {0xdc8bb7f34f95fb95ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_dtchdt_m_02
    {0xdc98940d190fa776ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_chaceysstaff_00
    {0xdcbf5a4d7c7a6d20ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_final_m_02
    {0xdcd799a2274214c5ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bar_aviator1
    {0xdd02db0f61e4bb6full, 'f', 'x', "hiker", {0, 60, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 0, 20}, false},  // a_f_x_aa_hiker_casual_mixed_mid_00
    {0xde21021c2403fb99ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_prolo_f_01
    {0xde589aeba385f818ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_discowdc_f_00
    {0xdecb98bd9a020e26ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_kstsh_f_00
    {0xdef0051e13590918ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_peeweesstaff_00
    {0xdfcd72097f775b6aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hhac_m_00
    {0xdfd6736eae43be37ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, true},  // cs_dirtycop_01
    {0xdff477347fac5072ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vc_policebike_00
    {0xe020ef3a1a48776full, 'm', 'x', "homeless person", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_m_x_aa_vagrant_mixed_mixed_low_00
    {0xe04153c9461ba415ull, 'm', 'x', "beachgoer", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_beachpop_swim_mixed_mid_00
    {0xe04258f0c2377648ull, 'f', 'm', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // g_f_m_kingfishers_00
    {0xe06b49c0f202d12eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // fro_gasme_f_01
    {0xe06f4c6c886baa9cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_watchdealer
    {0xe0c62e31266a361aull, 'f', 'm', "gang member", {0, 0, 0, 10, 0, 35, 0, 0, 0, 0, 55, 0, 0, 0, 0}, false},  // g_f_m_m7mara_00
    {0xe0d227a44387b3e9ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ab_policedispatch_00
    {0xe0dc02f70672b1b0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_debora
    {0xe101f0c412d99452ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_kc_policehelicopter_00
    {0xe10558767ec539c2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_tyler
    {0xe10e1b0a5f7a7714ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vnldr_m_01
    {0xe13881f55e3f51bcull, 'm', 'x', "scuba diver tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_scubaboat_mixed_mixed_mid_00
    {0xe224e2f178f6c9b7ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_fun_f_01
    {0xe254f90ce174c4d6ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ie_copsc_f_02
    {0xe2e530244aee6ad9ull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_bv_tacticallight_00
    {0xe30935864a8fdb5aull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_aa_armoredswat_00
    {0xe344f3e3ede0dc42ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_mattia
    {0xe38b33a0332ac182ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_beach_f_00
    {0xe3da5522a9365c52ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_seed_f_00
    {0xe3dc50294544f3dbull, 'm', 'x', "SWAT officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_tacticalheavy_00
    {0xe3f5afb2fea51347ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_srs_meet_m_00
    {0xe44a023b2db8ad08ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_kidnp_m_00
    {0xe4af8156c10e2148ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pent_f_00
    {0xe4c1bf3f1bc25ab6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_frank
    {0xe4d48e328ca57b92ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_shanese
    {0xe4e40736e366d491ull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_kl_genpop_casual_mixed_mid_00
    {0xe4e6c1229de1ff1full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_courtney_maypole
    {0xe51c07d47574e857ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_ali
    {0xe5305e7fc904e8d7ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_cont_m_01
    {0xe536778459b4f7d7ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gangi_m_01
    {0xe5871d63e02803c6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_cesar_navarro
    {0xe5d48559da4b2d16ull, 'm', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_touristbeachpop_sexy_mixed_high_00
    {0xe63f3ce2bac7c0c8ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzsdp_f_00
    {0xe65c5497b493ed90ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_scrapyardstaff_00
    {0xe666670d0d0827cfull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_vd_policehelicopter_00
    {0xe6cba91c740faa34ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bj
    {0xe7bcd0f2d1b571a2ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_hack_f_01
    {0xe7e014d482974e05ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_anchor_bartender
    {0xe7ec0fa1289d068eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_mugms_m_00
    {0xe80fccc0d913ff5full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_bianca_celestino
    {0xe81cdc6932ef2226ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_tower_f_02
    {0xe81f045cee8719b0ull, 'f', 'x', "beachgoer", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_beachpop_swim_mixed_mid_00
    {0xe83f85303d56c1d2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_zeek
    {0xe8a11ea55c95e245ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_imprt_m_00
    {0xe91a0b195db4537full, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_wb_policedispatch_00
    {0xe91fb772340e3bf0ull, 'f', 'o', "older local in sportswear", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_o_ca_activewear_casual_mixed_mid_00
    {0xe9648a99e2870f62ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_andrea
    {0xe966a3d1fad6c01cull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // m_air_scope_m_00
    {0xe9ba26995d2cb229ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_targp_m_00
    {0xe9de170957de53d4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_doug
    {0xe9e40ff3e6f88330ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_mlm_wrhs_m_00
    {0xe9f3537086d0599aull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_driverbus_00
    {0xea416df78323bc4eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_driby_m_01
    {0xea523942b0ce7b4aull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_hotel_m_00
    {0xea5a06371b0c55ceull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_duist_m_00
    {0xea60fa2057669f17ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_bchar_m_00
    {0xea63208e69650ea6ull, 'f', 'x', "firefighter", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_kc_firefighteruniform_00
    {0xea6faf33f6c82d0cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_benedict_halifax
    {0xeac9ac776adc479aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_president_russo
    {0xeaeb5344e157156full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ctpvt_m_00
    {0xeaf0f93068c22048ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ha_policeambient_00
    {0xeb357e38621b8c2eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_phil_cassidy
    {0xebc26226a6ac6c9eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_camila_fuentes
    {0xebed5e557341340dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_esctm_m_00
    {0xebf2f4587003dd16ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_ltf_00
    {0xec06bdc661abd630ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_final_f_00
    {0xec1cf6fdaf171cdcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_targf_m_00
    {0xece74ba1ce154a4bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_setup_m_00
    {0xed02678444710792ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_stadm_f_00
    {0xed445a06288453deull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dr_merle
    {0xed6158d43a843656ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_missy
    {0xed75019ec9f6e151ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_ca_policeambient_00
    {0xedd51b07ee42637aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_whale_f_00
    {0xedf385e8299a3c05ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_prolo_m_01
    {0xee01af7d857b53a9ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_spastaff_00
    {0xee073896447d8360ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_sexrb_m_00
    {0xee0bc65867d33532ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_bus_m_00
    {0xee3b7afa573a8dc0ull, 'f', 'x', "cigar lounge regular", {0, 0, 0, 0, 0, 70, 0, 0, 0, 0, 30, 0, 0, 0, 0}, false},  // fro_cigar_f_00
    {0xee5dd294d2928521ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_hotel_bartender
    {0xeee94ae8048b7c02ull, 'f', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // m_air_gang_f_00
    {0xef4d691e5d9496e6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_party_m_00
    {0xef6b3ffb9c2fc569ull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vb_policebike_00
    {0xef81c48f4bd40addull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_lexy_campbell
    {0xef9bb1ae64c02beaull, 'f', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_touristbeachpop_mixed_mixed_mid_00
    {0xefcedb53ec1feb25ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mtl_drive_m_01
    {0xefcfd42b948e15c3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_liquid_wilson
    {0xf014146aef77db48ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_pick_m_02
    {0xf019a3a9eab9c7a6ull, 'f', 'x', "hip-hop kid", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // a_f_x_aa_hiphop_casual_mixed_mid_00
    {0xf01eb2be7ca5d48eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ctpvt_f_00
    {0xf04e30c86aed4edbull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_karim
    {0xf096e6b4aad30ec3ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_kyle
    {0xf09eb89e2dc62aacull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_concessionstaff_00
    {0xf0c0e496e41765feull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // m_air_truck_m_03
    {0xf0cd97bb88dae7d4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_junky_m_01
    {0xf137511dfd7b98ebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_judd_beavan
    {0xf13ab4f40c70c42aull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_kl_barnaclebeauties_00
    {0xf1a4a15a3c5f920cull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_aa_barstaffformal_00
    {0xf1b508c8730603afull, 'm', 'y', "young local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_y_aa_skatewear_casual_mixed_mid_00
    {0xf1c824b3d7bb9ed1ull, 'm', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_deal_cook_m_00
    {0xf1e441649d940c24ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_manny_muscles
    {0xf21b7db3c98f9a00ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_rob_car_salesman
    {0xf24462a12a408ea6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_wrkvn_f_00
    {0xf250e0328349f344ull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_m_x_aa_municipalworker_00
    {0xf2ae901fb13e0d9dull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_ammunationrural_00
    {0xf2ca0ec097a58133ull, 'f', 'x', "mud park fan", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_mudpark_mixed_mixed_mid_00
    {0xf2ccd7f5bb46d40eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_alderneyjoes_00
    {0xf2e14bd4fcebb54full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_andy
    {0xf2f705fe98f8f648ull, 'f', 'x', "security guard", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // s_f_x_aa_securityguardwarehouse_00
    {0xf3084b25783c39ddull, 'f', 'x', "mud park fan", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // a_f_x_aa_mudpark_casual_heavy_mid_00
    {0xf339ee0be7e70b04ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_junky_m_00
    {0xf35e59f4aba901c0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_fmhe_m_00
    {0xf3bf0087c647b316ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // com_show_links_m_00
    {0xf404154f7cfdecaeull, 'm', 'y', "young clubber", {0, 20, 0, 15, 0, 15, 0, 12, 0, 8, 30, 0, 0, 0, 0}, false},  // a_m_y_aa_nightlife_casual_mixed_mid_00
    {0xf40449acf1e3bee4ull, 'f', 'y', "young beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_y_aa_touristbeachpop_sexy_mixed_mid_00
    {0xf409f72cee49ede6ull, 'm', 'm', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // g_m_m_finalchapter_00
    {0xf41bb20bfac84a2aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_train_f_00
    {0xf42f8e7f9018e224ull, 'm', 'o', "older local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_o_kl_genpop_casual_mixed_mid_00
    {0xf445696978a971d6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_f_x_aa_yachtwear_mixed_mixed_mid_00
    {0xf46587d7c52ead08ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_dig_data_f_00
    {0xf46eb42f183dd48bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_shirley_baker
    {0xf4791e219bec7b3full, 'm', 'x', "beachgoer", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_beachpop_swim_mixed_low_00
    {0xf4c175fb18a96af4ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_bv_abetteryousalon_00
    {0xf4f1a9b893d39366ull, 'm', 'x', "local at the beach", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // a_m_x_aa_localbeachpop_mixed_mixed_high_00
    {0xf51fb8723773133eull, 'f', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gangi_f_00
    {0xf5272bcca257400cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_hopoa_m_02
    {0xf551cd8e59139583ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_party_m_02
    {0xf579563aa27e13c6ull, 'm', 'x', "gang member", {16, 8, 12, 0, 0, 8, 0, 22, 0, 12, 22, 0, 0, 0, 0}, false},  // ie_gangi_m_00
    {0xf591d57ca7291f83ull, 'f', 'o', "older Cuban local", {0, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0}, false},  // a_f_o_aa_genpopcuban_mixed_mixed_mid_00
    {0xf5948766d202a327ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_whale_m_00
    {0xf5bca40c67084b25ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // ie_copsc_m_00
    {0xf65cf1ac7dc16c98ull, 'm', 'x', "beach tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_x_aa_touristbeachpop_mixed_mixed_high_00
    {0xf66bcdb7f4784504ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_party_m_00
    {0xf696e2e66386f821ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_fun_m_00
    {0xf69b6a5f674c049aull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cmp_gboat_f_00
    {0xf6d07de836d2458bull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_casual_mixed_low_00
    {0xf6fe62b2b303e5c2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_mny_escrt_m_00
    {0xf70a77529b4d7a1eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // cti_pil_rd_bug_m_00
    {0xf75276d7d0d1e9d3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_air_date_f_00
    {0xf755d4851f60cdd0ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_eco_frack_f_00
    {0xf77b9af8aff2d484ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_policehelicopter_00
    {0xf77e3d519688c722ull, 'm', 'x', "junkie", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_m_x_aa_junkie_mixed_mixed_low_00
    {0xf78bb15d0a04c78bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_bil_fun_f_00
    {0xf7b3837e7a3c51aeull, 'f', 'x', "tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_x_aa_tourist_casual_xxl_low_00
    {0xf7ba14742e80440aull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, true},  // cs_boobie_driver
    {0xf7ded7b8c9ae40d8ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_cnvy_m_00
    {0xf80f6f17b225274aull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_shane
    {0xf84d9d2f69d6cf91ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_drt_final_m_03
    {0xf86525c8b70a3672ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dardan
    {0xf8bc61e07ca8a431ull, 'm', 'y', "young Cuban local", {0, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0}, false},  // a_m_y_aa_genpopcuban_casual_mixed_mid_00
    {0xf8df3fcdb50fedcfull, 'm', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // a_m_x_aa_mountainbiker_sport_mixed_mid_00
    {0xf8f1e574579fd5c0ull, 'f', 'x', "worker", {5, 25, 0, 0, 0, 10, 0, 15, 0, 0, 20, 0, 0, 0, 25}, false},  // sfh_taxi_f_00
    {0xf912fe88a463c443ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_thiago
    {0xf93649c456065f0eull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // csc_stu_plane_f_00
    {0xf97f8d6320da660eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_rager_m_00
    {0xf9b2513afa3db54cull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_abel
    {0xf9b2c19dc4acebefull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_secdd_m_00
    {0xf9f15f93b83ee75dull, 'f', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_f_x_vb_policebeach_00
    {0xfa11175ea847539dull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_gil_reynolds
    {0xfa190cf18324a6f2ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_lorena_caminos
    {0xfa25fe0cdaf5b302ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_ammunationphils_00
    {0xfa4ee6e615c0dff3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_parkingattendant_00
    {0xfacd9cd807787fdfull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzsubstn_m_00
    {0xfaf085b433ba5fb1ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_ctpvr_m_00
    {0xfb38739e1536b27full, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_ab_policedispatch_00
    {0xfbbc7f220fcba690ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_flrob_m_00
    {0xfbc6586561543e14ull, 'f', 'y', "young glamorous tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_f_y_aa_touristglam_sexy_mixed_mid_00
    {0xfc355568aede03d3ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_vrbow_f_00
    {0xfc8b0d7f53e843cdull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_roscoe
    {0xfc96670b646f894bull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_haufw_f_00
    {0xfc9a08357559795full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_giorgio_gallo
    {0xfcb2c15a352c36c0ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_scuff_m_00
    {0xfccf606640ec9a54ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_windw_m_00
    {0xfcd23ec5acacf007ull, 'f', 'x', "biker", {0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85}, false},  // cmp_clubh_f_00
    {0xfcd7e3a6de7a1ca3ull, 'm', 'x', "police officer", {0, 45, 0, 0, 0, 0, 0, 5, 0, 0, 15, 5, 0, 0, 30}, false},  // s_m_x_mc_policeambient_00
    {0xfcd851080aec0ab9ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_clb_meet_m_00
    {0xfcf77edd716046ebull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jalen_wang
    {0xfd6f254067700879ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_int_chase_m_01
    {0xfd7a95b8da6e97c6ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_drive_m_00
    {0xfd8be3600d59cc8bull, 'm', 'm', "rich tourist", {0, 12, 0, 12, 16, 0, 14, 0, 12, 0, 0, 10, 14, 10, 0}, false},  // a_m_m_aa_touristhigh_mixed_mixed_high_00
    {0xfdd3edb2259ccadcull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_rob_bank_m_00
    {0xfdd9ed0fbd176350ull, 'f', 'x', "service worker", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_barstaffcasual_00
    {0xfdf922506d5063c5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ie_dgthf_m_00
    {0xfe1114ef4c817f7eull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_m_x_ca_hairbyclair_00
    {0xfe15af79c04984b6ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // ex_puzzkkp_f_00
    {0xfe5e4104bcfaca32ull, 'f', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // s_f_x_aa_airlineattendant_00
    {0xfe7a811a27ea69a5ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_wade_howard
    {0xff4643a0ddd8fa46ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_dante_fresh
    {0xff64dd38e19cd13bull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, false},  // m_ban_final_m_03
    {0xff74081fcec5d72full, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_arnold_rubio
    {0xffc7a298fa5e0088ull, 'm', 'x', "local", {6, 18, 5, 0, 0, 14, 0, 10, 0, 5, 22, 6, 4, 0, 10}, true},  // cs_jada_watts
};
