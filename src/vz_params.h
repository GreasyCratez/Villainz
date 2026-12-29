// Written by tools/spec.py: do not edit. The order and the ids are permanent.
#pragma once
#include "mpc_plugin.h"
namespace vz {
enum Param { k_volume, k_o1shape, k_o1oct, k_o1semi, k_o1detune, k_o1level, k_o1bal, k_o1pw, k_o1pwmsrc, k_o1pwm, k_o1fmsrc, k_o1fm, k_o1ktrk, k_o1bend, k_o1brill, k_o1steps, k_o2shape, k_o2oct, k_o2semi, k_o2detune, k_o2level, k_o2bal, k_o2pw, k_o2pwmsrc, k_o2pwm, k_o2fmsrc, k_o2fm, k_o2ktrk, k_o2bend, k_o2brill, k_o2steps, k_o3shape, k_o3oct, k_o3semi, k_o3detune, k_o3level, k_o3bal, k_o3pw, k_o3pwmsrc, k_o3pwm, k_o3fmsrc, k_o3fm, k_o3ktrk, k_o3bend, k_o3brill, k_o3steps, k_sync, k_ringlev, k_ringbal, k_noiselev, k_noisebal, k_noisecol, k_alloc, k_unison, k_unidet, k_glide, k_glidemode, k_gliderate, k_pitchsrc, k_pitchamt, k_f1type, k_f1cut, k_f1res, k_f1env, k_f1ktrk, k_f1envvel, k_f1modsrc, k_f1mod, k_f1fmsrc, k_f1fm, k_f1drive, k_f1curve, k_f1pan, k_f1pansrc, k_f1panamt, k_f2type, k_f2cut, k_f2res, k_f2env, k_f2ktrk, k_f2envvel, k_f2modsrc, k_f2mod, k_f2fmsrc, k_f2fm, k_f2drive, k_f2curve, k_f2pan, k_f2pansrc, k_f2panamt, k_routing, k_ampvol, k_ampvel, k_femode, k_fea, k_feal, k_fed, k_fes, k_fed2, k_fes2, k_fer, k_aemode, k_aea, k_aeal, k_aed, k_aes, k_aed2, k_aes2, k_aer, k_e3mode, k_e3a, k_e3al, k_e3d, k_e3s, k_e3d2, k_e3s2, k_e3r, k_e4mode, k_e4a, k_e4al, k_e4d, k_e4s, k_e4d2, k_e4s2, k_e4r, k_l1shape, k_l1speed, k_l1sync, k_l1clock, k_l1phase, k_l1ktrk, k_l1delay, k_l1fade, k_l2shape, k_l2speed, k_l2sync, k_l2clock, k_l2phase, k_l2ktrk, k_l2delay, k_l2fade, k_l3shape, k_l3speed, k_l3sync, k_l3clock, k_l3phase, k_l3ktrk, k_l3delay, k_l3fade, k_m1src, k_m1amt, k_m1dst, k_m2src, k_m2amt, k_m2dst, k_m3src, k_m3amt, k_m3dst, k_m4src, k_m4amt, k_m4dst, k_m5src, k_m5amt, k_m5dst, k_m6src, k_m6amt, k_m6dst, k_m7src, k_m7amt, k_m7dst, k_m8src, k_m8amt, k_m8dst, k_m9src, k_m9amt, k_m9dst, k_m10src, k_m10amt, k_m10dst, k_m11src, k_m11amt, k_m11dst, k_m12src, k_m12amt, k_m12dst, k_m13src, k_m13amt, k_m13dst, k_m14src, k_m14amt, k_m14dst, k_m15src, k_m15amt, k_m15dst, k_m16src, k_m16amt, k_m16dst, k_md1a, k_md1b, k_md1op, k_md1c, k_md2a, k_md2b, k_md2op, k_md2c, k_md3a, k_md3b, k_md3op, k_md3c, k_md4a, k_md4b, k_md4op, k_md4c, k_x1type, k_x1mix, k_x1p1, k_x1p2, k_x1p3, k_x1p4, k_x1p5, k_x1p6, k_x1p7, k_x2type, k_x2mix, k_x2p1, k_x2p2, k_x2p3, k_x2p4, k_x2p5, k_x2p6, k_x2p7, k_arpmode, k_arpclock, k_arptempo, k_arppat, k_arpdir, k_arpoct, k_arplen, k_arptf, k_arpvel, k_arpplen, k_arpreset, k_s1st, k_s1ac, k_s1gl, k_s1tm, k_s1ln, k_s2st, k_s2ac, k_s2gl, k_s2tm, k_s2ln, k_s3st, k_s3ac, k_s3gl, k_s3tm, k_s3ln, k_s4st, k_s4ac, k_s4gl, k_s4tm, k_s4ln, k_s5st, k_s5ac, k_s5gl, k_s5tm, k_s5ln, k_s6st, k_s6ac, k_s6gl, k_s6tm, k_s6ln, k_s7st, k_s7ac, k_s7gl, k_s7tm, k_s7ln, k_s8st, k_s8ac, k_s8gl, k_s8tm, k_s8ln, k_s9st, k_s9ac, k_s9gl, k_s9tm, k_s9ln, k_s10st, k_s10ac, k_s10gl, k_s10tm, k_s10ln, k_s11st, k_s11ac, k_s11gl, k_s11tm, k_s11ln, k_s12st, k_s12ac, k_s12gl, k_s12tm, k_s12ln, k_s13st, k_s13ac, k_s13gl, k_s13tm, k_s13ln, k_s14st, k_s14ac, k_s14gl, k_s14tm, k_s14ln, k_s15st, k_s15ac, k_s15gl, k_s15tm, k_s15ln, k_s16st, k_s16ac, k_s16gl, k_s16tm, k_s16ln, k_oscsel, k_filsel, k_modsel, k_mslot, k_screen, k_page, k_steppos, k_k1, k_k2, k_k3, k_k4, k_k5, k_k6, k_k7, k_k8, k_k9, k_k10, k_k11, k_k12, k_da, k_db, k_est, k_eac, k_egl, k_etm, k_eln, k_g0, k_g1, k_g2, k_g3, k_g4, k_g5, k_g6, k_g7, k_g8, k_g9, k_g10, k_g11, k_g12, k_g13, k_g14, k_g15, k_g16, k_g17, k_g18, k_g19, k_g20, k_g21, k_g22, k_g23, k_g24, k_g25, k_g26, k_g27, k_g28, k_g29, k_g30, k_g31, k_g32, k_g33, k_g34, k_g35, k_g36, k_g37, k_g38, k_g39, k_g40, k_g41, k_g42, k_g43, k_g44, k_g45, k_g46, k_g47, k_g48, k_g49, k_g50, k_g51, k_g52, k_g53, k_g54, k_g55, k_g56, k_g57, k_g58, k_g59, k_g60, k_g61, k_g62, k_g63, k_t_title, k_t_pageno, k_t_namea, k_t_nameb, k_t_playname, kCount };
constexpr int kSound = 322, kPanel = 329, kProxy = 329, kDisplay = 348, kCols = 64;
constexpr int kOscStride = 15, kFilStride = 15, kEnvStride = 8, kLfoStride = 8, kStepStride = 5;
enum OscF { o_shape, o_oct, o_semi, o_detune, o_level, o_bal, o_pw, o_pwmsrc, o_pwm, o_fmsrc, o_fm, o_ktrk, o_bend, o_brill, o_steps };
enum FilF { f_type, f_cut, f_res, f_env, f_ktrk, f_envvel, f_modsrc, f_mod, f_fmsrc, f_fm, f_drive, f_curve, f_pan, f_pansrc, f_panamt };
enum EnvF { e_mode, e_a, e_al, e_d, e_s, e_d2, e_s2, e_r };
enum LfoF { l_shape, l_speed, l_sync, l_clock, l_phase, l_ktrk, l_delay, l_fade };
constexpr int kTables = 32, kDests = 54, kSources = 31;
enum Dest { D_Pitch, D_O1_Pitch, D_O1_FM, D_O1_PW, D_O2_Pitch, D_O2_FM, D_O2_PW, D_O3_Pitch, D_O3_FM, D_O3_PW, D_O1_Level, D_O1_Bal, D_O2_Level, D_O2_Bal, D_O3_Level, D_O3_Bal, D_Ring_Level, D_Ring_Bal, D_Noise_Level, D_Noise_Bal, D_F1_Cutoff, D_F1_Reson, D_F1_FM, D_F1_Drive, D_F1_Pan, D_F2_Cutoff, D_F2_Reson, D_F2_FM, D_F2_Drive, D_F2_Pan, D_Volume, D_LFO1_Speed, D_LFO2_Speed, D_LFO3_Speed, D_FE_Attack, D_FE_Decay, D_FE_Sust, D_FE_Release, D_AE_Attack, D_AE_Decay, D_AE_Sust, D_AE_Release, D_E3_Attack, D_E3_Decay, D_E3_Sust, D_E3_Release, D_E4_Attack, D_E4_Decay, D_E4_Sust, D_E4_Release, D_M1_Amount, D_M2_Amount, D_M3_Amount, D_M4_Amount };
inline mpc::Param descriptor(int i) {
    switch (i) {
    case 0: { mpc::Param p = mpc::intParam("volume","Volume",0,127,100); p.automatable = true; return p; }
    case 1: { mpc::Param p = mpc::choiceParam("o1shape","Osc1 Shape",{"Off","Pulse","Saw","Triangle","Sine","Glass Bell","Vowel Arc","Sync Sweep","PWM Fold","Organ Stops","Reed","Hollow Pipe","Saw Bloom","Square Melt","Formant Low","Formant High","Robot Talk","Tine","Mallet","Choir Haze","Brass Edge","Resonant Peak","Comb Teeth","Odd Stack","Octave Ladder","Fifths","Metal Plate","Noise Grit","Bit Stairs","Phase Bend","Window Sync","Pluck Decay","Thin Wire","Deep Sub","Spectral Walk","Double Peak","Crystal"},2); p.automatable = true; return p; }
    case 2: { mpc::Param p = mpc::choiceParam("o1oct","Osc1 Octave",{"128'","64'","32'","16'","8'","4'","2'","1'","1/2'"},4); p.automatable = true; return p; }
    case 3: { mpc::Param p = mpc::intParam("o1semi","Osc1 Semi",-12,12,0); p.automatable = true; return p; }
    case 4: { mpc::Param p = mpc::intParam("o1detune","Osc1 Detune",-64,63,0); p.automatable = true; return p; }
    case 5: { mpc::Param p = mpc::intParam("o1level","Osc1 Level",0,127,127); p.automatable = true; return p; }
    case 6: { mpc::Param p = mpc::intParam("o1bal","Osc1 Balance",-64,63,-64); p.automatable = true; return p; }
    case 7: { mpc::Param p = mpc::intParam("o1pw","Osc1 PulseWidth",0,127,127); p.automatable = true; return p; }
    case 8: { mpc::Param p = mpc::choiceParam("o1pwmsrc","Osc1 PWM Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 9: { mpc::Param p = mpc::intParam("o1pwm","Osc1 PWM Amt",-64,63,0); p.automatable = true; return p; }
    case 10: { mpc::Param p = mpc::choiceParam("o1fmsrc","Osc1 FM Src",{"off","Osc 1","Osc 2","Osc 3","Noise","LFO 1","LFO 2","LFO 3","FilterEnv","AmpEnv","Env 3","Env 4"},0); p.automatable = true; return p; }
    case 11: { mpc::Param p = mpc::intParam("o1fm","Osc1 FM Amt",0,127,0); p.automatable = true; return p; }
    case 12: { mpc::Param p = mpc::intParam("o1ktrk","Osc1 Keytrack",-100,98,50); p.automatable = true; return p; }
    case 13: { mpc::Param p = mpc::intParam("o1bend","Osc1 Bend",-24,24,2); p.automatable = true; return p; }
    case 14: { mpc::Param p = mpc::intParam("o1brill","Osc1 Brilliance",0,127,64); p.automatable = true; return p; }
    case 15: { mpc::Param p = mpc::choiceParam("o1steps","Osc1 WT Steps",{"Smooth","Stepped"},0); p.automatable = true; return p; }
    case 16: { mpc::Param p = mpc::choiceParam("o2shape","Osc2 Shape",{"Off","Pulse","Saw","Triangle","Sine","Glass Bell","Vowel Arc","Sync Sweep","PWM Fold","Organ Stops","Reed","Hollow Pipe","Saw Bloom","Square Melt","Formant Low","Formant High","Robot Talk","Tine","Mallet","Choir Haze","Brass Edge","Resonant Peak","Comb Teeth","Odd Stack","Octave Ladder","Fifths","Metal Plate","Noise Grit","Bit Stairs","Phase Bend","Window Sync","Pluck Decay","Thin Wire","Deep Sub","Spectral Walk","Double Peak","Crystal"},0); p.automatable = true; return p; }
    case 17: { mpc::Param p = mpc::choiceParam("o2oct","Osc2 Octave",{"128'","64'","32'","16'","8'","4'","2'","1'","1/2'"},4); p.automatable = true; return p; }
    case 18: { mpc::Param p = mpc::intParam("o2semi","Osc2 Semi",-12,12,0); p.automatable = true; return p; }
    case 19: { mpc::Param p = mpc::intParam("o2detune","Osc2 Detune",-64,63,0); p.automatable = true; return p; }
    case 20: { mpc::Param p = mpc::intParam("o2level","Osc2 Level",0,127,0); p.automatable = true; return p; }
    case 21: { mpc::Param p = mpc::intParam("o2bal","Osc2 Balance",-64,63,-64); p.automatable = true; return p; }
    case 22: { mpc::Param p = mpc::intParam("o2pw","Osc2 PulseWidth",0,127,64); p.automatable = true; return p; }
    case 23: { mpc::Param p = mpc::choiceParam("o2pwmsrc","Osc2 PWM Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 24: { mpc::Param p = mpc::intParam("o2pwm","Osc2 PWM Amt",-64,63,0); p.automatable = true; return p; }
    case 25: { mpc::Param p = mpc::choiceParam("o2fmsrc","Osc2 FM Src",{"off","Osc 1","Osc 2","Osc 3","Noise","LFO 1","LFO 2","LFO 3","FilterEnv","AmpEnv","Env 3","Env 4"},0); p.automatable = true; return p; }
    case 26: { mpc::Param p = mpc::intParam("o2fm","Osc2 FM Amt",0,127,0); p.automatable = true; return p; }
    case 27: { mpc::Param p = mpc::intParam("o2ktrk","Osc2 Keytrack",-100,98,50); p.automatable = true; return p; }
    case 28: { mpc::Param p = mpc::intParam("o2bend","Osc2 Bend",-24,24,2); p.automatable = true; return p; }
    case 29: { mpc::Param p = mpc::intParam("o2brill","Osc2 Brilliance",0,127,64); p.automatable = true; return p; }
    case 30: { mpc::Param p = mpc::choiceParam("o2steps","Osc2 WT Steps",{"Smooth","Stepped"},0); p.automatable = true; return p; }
    case 31: { mpc::Param p = mpc::choiceParam("o3shape","Osc3 Shape",{"Off","Pulse","Saw","Triangle","Sine"},0); p.automatable = true; return p; }
    case 32: { mpc::Param p = mpc::choiceParam("o3oct","Osc3 Octave",{"128'","64'","32'","16'","8'","4'","2'","1'","1/2'"},4); p.automatable = true; return p; }
    case 33: { mpc::Param p = mpc::intParam("o3semi","Osc3 Semi",-12,12,0); p.automatable = true; return p; }
    case 34: { mpc::Param p = mpc::intParam("o3detune","Osc3 Detune",-64,63,0); p.automatable = true; return p; }
    case 35: { mpc::Param p = mpc::intParam("o3level","Osc3 Level",0,127,0); p.automatable = true; return p; }
    case 36: { mpc::Param p = mpc::intParam("o3bal","Osc3 Balance",-64,63,-64); p.automatable = true; return p; }
    case 37: { mpc::Param p = mpc::intParam("o3pw","Osc3 PulseWidth",0,127,64); p.automatable = true; return p; }
    case 38: { mpc::Param p = mpc::choiceParam("o3pwmsrc","Osc3 PWM Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 39: { mpc::Param p = mpc::intParam("o3pwm","Osc3 PWM Amt",-64,63,0); p.automatable = true; return p; }
    case 40: { mpc::Param p = mpc::choiceParam("o3fmsrc","Osc3 FM Src",{"off","Osc 1","Osc 2","Osc 3","Noise","LFO 1","LFO 2","LFO 3","FilterEnv","AmpEnv","Env 3","Env 4"},0); p.automatable = true; return p; }
    case 41: { mpc::Param p = mpc::intParam("o3fm","Osc3 FM Amt",0,127,0); p.automatable = true; return p; }
    case 42: { mpc::Param p = mpc::intParam("o3ktrk","Osc3 Keytrack",-100,98,50); p.automatable = true; return p; }
    case 43: { mpc::Param p = mpc::intParam("o3bend","Osc3 Bend",-24,24,2); p.automatable = true; return p; }
    case 44: { mpc::Param p = mpc::intParam("o3brill","Osc3 Brilliance",0,127,64); p.automatable = true; return p; }
    case 45: { mpc::Param p = mpc::choiceParam("o3steps","Osc3 WT Steps",{"Smooth","Stepped"},0); p.automatable = true; return p; }
    case 46: { mpc::Param p = mpc::choiceParam("sync","Osc2 Sync",{"Off","On"},0); p.automatable = true; return p; }
    case 47: { mpc::Param p = mpc::intParam("ringlev","Ring Level",0,127,0); p.automatable = true; return p; }
    case 48: { mpc::Param p = mpc::intParam("ringbal","Ring Balance",-64,63,-64); p.automatable = true; return p; }
    case 49: { mpc::Param p = mpc::intParam("noiselev","Noise Level",0,127,0); p.automatable = true; return p; }
    case 50: { mpc::Param p = mpc::intParam("noisebal","Noise Bal",-64,63,-64); p.automatable = true; return p; }
    case 51: { mpc::Param p = mpc::intParam("noisecol","Noise Colour",-64,63,0); p.automatable = true; return p; }
    case 52: { mpc::Param p = mpc::choiceParam("alloc","Allocation",{"Poly","Mono"},0); p.automatable = true; return p; }
    case 53: { mpc::Param p = mpc::choiceParam("unison","Unisono",{"off","dual","3","4","5","6"},0); p.automatable = true; return p; }
    case 54: { mpc::Param p = mpc::intParam("unidet","Uni Detune",0,127,20); p.automatable = true; return p; }
    case 55: { mpc::Param p = mpc::choiceParam("glide","Glide",{"Off","On"},0); p.automatable = true; return p; }
    case 56: { mpc::Param p = mpc::choiceParam("glidemode","Glide Mode",{"Portamento","fingered P","Glissando","fingered G"},0); p.automatable = true; return p; }
    case 57: { mpc::Param p = mpc::intParam("gliderate","Glide Rate",0,127,40); p.automatable = true; return p; }
    case 58: { mpc::Param p = mpc::choiceParam("pitchsrc","Pitch Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},2); p.automatable = true; return p; }
    case 59: { mpc::Param p = mpc::intParam("pitchamt","Pitch Amt",-64,63,0); p.automatable = true; return p; }
    case 60: { mpc::Param p = mpc::choiceParam("f1type","F1 Type",{"Bypass","LP 24dB","LP 12dB","BP 24dB","BP 12dB","HP 24dB","HP 12dB","Notch 24","Notch 12","Comb +","Comb -","Wave LP"},1); p.automatable = true; return p; }
    case 61: { mpc::Param p = mpc::intParam("f1cut","F1 Cutoff",0,127,90); p.automatable = true; return p; }
    case 62: { mpc::Param p = mpc::intParam("f1res","F1 Resonance",0,127,20); p.automatable = true; return p; }
    case 63: { mpc::Param p = mpc::intParam("f1env","F1 Env Amt",-64,63,20); p.automatable = true; return p; }
    case 64: { mpc::Param p = mpc::intParam("f1ktrk","F1 Keytrack",-100,98,25); p.automatable = true; return p; }
    case 65: { mpc::Param p = mpc::intParam("f1envvel","F1 Env Velo",-64,63,0); p.automatable = true; return p; }
    case 66: { mpc::Param p = mpc::choiceParam("f1modsrc","F1 Mod Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 67: { mpc::Param p = mpc::intParam("f1mod","F1 Mod Amt",-64,63,0); p.automatable = true; return p; }
    case 68: { mpc::Param p = mpc::choiceParam("f1fmsrc","F1 FM Src",{"off","Osc 1","Osc 2","Osc 3","Noise","LFO 1","LFO 2","LFO 3","FilterEnv","AmpEnv","Env 3","Env 4"},0); p.automatable = true; return p; }
    case 69: { mpc::Param p = mpc::intParam("f1fm","F1 FM Amt",0,127,0); p.automatable = true; return p; }
    case 70: { mpc::Param p = mpc::intParam("f1drive","F1 Drive",0,127,0); p.automatable = true; return p; }
    case 71: { mpc::Param p = mpc::choiceParam("f1curve","F1 Curve",{"Clipping","Tube","Hard","Medium","Soft","Pickup 1","Pickup 2","Rectifier","Square","Binary","Overflow","Sine Shape","Osc 1 Mod"},1); p.automatable = true; return p; }
    case 72: { mpc::Param p = mpc::intParam("f1pan","F1 Pan",-64,63,0); p.automatable = true; return p; }
    case 73: { mpc::Param p = mpc::choiceParam("f1pansrc","F1 Pan Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 74: { mpc::Param p = mpc::intParam("f1panamt","F1 Pan Amt",-64,63,0); p.automatable = true; return p; }
    case 75: { mpc::Param p = mpc::choiceParam("f2type","F2 Type",{"Bypass","LP 24dB","LP 12dB","BP 24dB","BP 12dB","HP 24dB","HP 12dB","Notch 24","Notch 12","Comb +","Comb -","Wave LP"},0); p.automatable = true; return p; }
    case 76: { mpc::Param p = mpc::intParam("f2cut","F2 Cutoff",0,127,127); p.automatable = true; return p; }
    case 77: { mpc::Param p = mpc::intParam("f2res","F2 Resonance",0,127,20); p.automatable = true; return p; }
    case 78: { mpc::Param p = mpc::intParam("f2env","F2 Env Amt",-64,63,0); p.automatable = true; return p; }
    case 79: { mpc::Param p = mpc::intParam("f2ktrk","F2 Keytrack",-100,98,25); p.automatable = true; return p; }
    case 80: { mpc::Param p = mpc::intParam("f2envvel","F2 Env Velo",-64,63,0); p.automatable = true; return p; }
    case 81: { mpc::Param p = mpc::choiceParam("f2modsrc","F2 Mod Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 82: { mpc::Param p = mpc::intParam("f2mod","F2 Mod Amt",-64,63,0); p.automatable = true; return p; }
    case 83: { mpc::Param p = mpc::choiceParam("f2fmsrc","F2 FM Src",{"off","Osc 1","Osc 2","Osc 3","Noise","LFO 1","LFO 2","LFO 3","FilterEnv","AmpEnv","Env 3","Env 4"},0); p.automatable = true; return p; }
    case 84: { mpc::Param p = mpc::intParam("f2fm","F2 FM Amt",0,127,0); p.automatable = true; return p; }
    case 85: { mpc::Param p = mpc::intParam("f2drive","F2 Drive",0,127,0); p.automatable = true; return p; }
    case 86: { mpc::Param p = mpc::choiceParam("f2curve","F2 Curve",{"Clipping","Tube","Hard","Medium","Soft","Pickup 1","Pickup 2","Rectifier","Square","Binary","Overflow","Sine Shape","Osc 1 Mod"},1); p.automatable = true; return p; }
    case 87: { mpc::Param p = mpc::intParam("f2pan","F2 Pan",-64,63,0); p.automatable = true; return p; }
    case 88: { mpc::Param p = mpc::choiceParam("f2pansrc","F2 Pan Src",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},1); p.automatable = true; return p; }
    case 89: { mpc::Param p = mpc::intParam("f2panamt","F2 Pan Amt",-64,63,0); p.automatable = true; return p; }
    case 90: { mpc::Param p = mpc::choiceParam("routing","Routing",{"parallel","serial"},0); p.automatable = true; return p; }
    case 91: { mpc::Param p = mpc::intParam("ampvol","Amp Volume",0,127,100); p.automatable = true; return p; }
    case 92: { mpc::Param p = mpc::intParam("ampvel","Amp Velocity",-64,63,24); p.automatable = true; return p; }
    case 93: { mpc::Param p = mpc::choiceParam("femode","FiltEnv Mode",{"ADSR","ADS1DS2R","One Shot","Loop S1S2","Loop All"},0); p.automatable = true; return p; }
    case 94: { mpc::Param p = mpc::intParam("fea","FiltEnv Attack",0,127,0); p.automatable = true; return p; }
    case 95: { mpc::Param p = mpc::intParam("feal","FiltEnv A Level",0,127,127); p.automatable = true; return p; }
    case 96: { mpc::Param p = mpc::intParam("fed","FiltEnv Decay",0,127,64); p.automatable = true; return p; }
    case 97: { mpc::Param p = mpc::intParam("fes","FiltEnv Sustain",0,127,64); p.automatable = true; return p; }
    case 98: { mpc::Param p = mpc::intParam("fed2","FiltEnv Decay 2",0,127,64); p.automatable = true; return p; }
    case 99: { mpc::Param p = mpc::intParam("fes2","FiltEnv Sustain 2",0,127,64); p.automatable = true; return p; }
    case 100: { mpc::Param p = mpc::intParam("fer","FiltEnv Release",0,127,20); p.automatable = true; return p; }
    case 101: { mpc::Param p = mpc::choiceParam("aemode","AmpEnv Mode",{"ADSR","ADS1DS2R","One Shot","Loop S1S2","Loop All"},0); p.automatable = true; return p; }
    case 102: { mpc::Param p = mpc::intParam("aea","AmpEnv Attack",0,127,0); p.automatable = true; return p; }
    case 103: { mpc::Param p = mpc::intParam("aeal","AmpEnv A Level",0,127,127); p.automatable = true; return p; }
    case 104: { mpc::Param p = mpc::intParam("aed","AmpEnv Decay",0,127,64); p.automatable = true; return p; }
    case 105: { mpc::Param p = mpc::intParam("aes","AmpEnv Sustain",0,127,127); p.automatable = true; return p; }
    case 106: { mpc::Param p = mpc::intParam("aed2","AmpEnv Decay 2",0,127,64); p.automatable = true; return p; }
    case 107: { mpc::Param p = mpc::intParam("aes2","AmpEnv Sustain 2",0,127,64); p.automatable = true; return p; }
    case 108: { mpc::Param p = mpc::intParam("aer","AmpEnv Release",0,127,20); p.automatable = true; return p; }
    case 109: { mpc::Param p = mpc::choiceParam("e3mode","Env3 Mode",{"ADSR","ADS1DS2R","One Shot","Loop S1S2","Loop All"},0); p.automatable = true; return p; }
    case 110: { mpc::Param p = mpc::intParam("e3a","Env3 Attack",0,127,0); p.automatable = true; return p; }
    case 111: { mpc::Param p = mpc::intParam("e3al","Env3 A Level",0,127,127); p.automatable = true; return p; }
    case 112: { mpc::Param p = mpc::intParam("e3d","Env3 Decay",0,127,64); p.automatable = true; return p; }
    case 113: { mpc::Param p = mpc::intParam("e3s","Env3 Sustain",0,127,64); p.automatable = true; return p; }
    case 114: { mpc::Param p = mpc::intParam("e3d2","Env3 Decay 2",0,127,64); p.automatable = true; return p; }
    case 115: { mpc::Param p = mpc::intParam("e3s2","Env3 Sustain 2",0,127,64); p.automatable = true; return p; }
    case 116: { mpc::Param p = mpc::intParam("e3r","Env3 Release",0,127,20); p.automatable = true; return p; }
    case 117: { mpc::Param p = mpc::choiceParam("e4mode","Env4 Mode",{"ADSR","ADS1DS2R","One Shot","Loop S1S2","Loop All"},0); p.automatable = true; return p; }
    case 118: { mpc::Param p = mpc::intParam("e4a","Env4 Attack",0,127,0); p.automatable = true; return p; }
    case 119: { mpc::Param p = mpc::intParam("e4al","Env4 A Level",0,127,127); p.automatable = true; return p; }
    case 120: { mpc::Param p = mpc::intParam("e4d","Env4 Decay",0,127,64); p.automatable = true; return p; }
    case 121: { mpc::Param p = mpc::intParam("e4s","Env4 Sustain",0,127,64); p.automatable = true; return p; }
    case 122: { mpc::Param p = mpc::intParam("e4d2","Env4 Decay 2",0,127,64); p.automatable = true; return p; }
    case 123: { mpc::Param p = mpc::intParam("e4s2","Env4 Sustain 2",0,127,64); p.automatable = true; return p; }
    case 124: { mpc::Param p = mpc::intParam("e4r","Env4 Release",0,127,20); p.automatable = true; return p; }
    case 125: { mpc::Param p = mpc::choiceParam("l1shape","LFO1 Shape",{"Sine","Triangle","Square","Saw","Random","S&H"},1); p.automatable = true; return p; }
    case 126: { mpc::Param p = mpc::intParam("l1speed","LFO1 Speed",0,127,70); p.automatable = true; return p; }
    case 127: { mpc::Param p = mpc::choiceParam("l1sync","LFO1 Sync",{"Off","On"},0); p.automatable = true; return p; }
    case 128: { mpc::Param p = mpc::choiceParam("l1clock","LFO1 Clocked",{"Off","On"},0); p.automatable = true; return p; }
    case 129: { mpc::Param p = mpc::intParam("l1phase","LFO1 Phase",0,36,0); p.automatable = true; return p; }
    case 130: { mpc::Param p = mpc::intParam("l1ktrk","LFO1 Keytrack",-100,98,0); p.automatable = true; return p; }
    case 131: { mpc::Param p = mpc::intParam("l1delay","LFO1 Delay",0,127,0); p.automatable = true; return p; }
    case 132: { mpc::Param p = mpc::intParam("l1fade","LFO1 Fade",-64,63,0); p.automatable = true; return p; }
    case 133: { mpc::Param p = mpc::choiceParam("l2shape","LFO2 Shape",{"Sine","Triangle","Square","Saw","Random","S&H"},0); p.automatable = true; return p; }
    case 134: { mpc::Param p = mpc::intParam("l2speed","LFO2 Speed",0,127,40); p.automatable = true; return p; }
    case 135: { mpc::Param p = mpc::choiceParam("l2sync","LFO2 Sync",{"Off","On"},0); p.automatable = true; return p; }
    case 136: { mpc::Param p = mpc::choiceParam("l2clock","LFO2 Clocked",{"Off","On"},0); p.automatable = true; return p; }
    case 137: { mpc::Param p = mpc::intParam("l2phase","LFO2 Phase",0,36,0); p.automatable = true; return p; }
    case 138: { mpc::Param p = mpc::intParam("l2ktrk","LFO2 Keytrack",-100,98,0); p.automatable = true; return p; }
    case 139: { mpc::Param p = mpc::intParam("l2delay","LFO2 Delay",0,127,0); p.automatable = true; return p; }
    case 140: { mpc::Param p = mpc::intParam("l2fade","LFO2 Fade",-64,63,0); p.automatable = true; return p; }
    case 141: { mpc::Param p = mpc::choiceParam("l3shape","LFO3 Shape",{"Sine","Triangle","Square","Saw","Random","S&H"},0); p.automatable = true; return p; }
    case 142: { mpc::Param p = mpc::intParam("l3speed","LFO3 Speed",0,127,55); p.automatable = true; return p; }
    case 143: { mpc::Param p = mpc::choiceParam("l3sync","LFO3 Sync",{"Off","On"},0); p.automatable = true; return p; }
    case 144: { mpc::Param p = mpc::choiceParam("l3clock","LFO3 Clocked",{"Off","On"},0); p.automatable = true; return p; }
    case 145: { mpc::Param p = mpc::intParam("l3phase","LFO3 Phase",0,36,0); p.automatable = true; return p; }
    case 146: { mpc::Param p = mpc::intParam("l3ktrk","LFO3 Keytrack",-100,98,0); p.automatable = true; return p; }
    case 147: { mpc::Param p = mpc::intParam("l3delay","LFO3 Delay",0,127,0); p.automatable = true; return p; }
    case 148: { mpc::Param p = mpc::intParam("l3fade","LFO3 Fade",-64,63,0); p.automatable = true; return p; }
    case 149: { mpc::Param p = mpc::choiceParam("m1src","Mtx1 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 150: { mpc::Param p = mpc::intParam("m1amt","Mtx1 Amount",-64,63,0); p.automatable = true; return p; }
    case 151: { mpc::Param p = mpc::choiceParam("m1dst","Mtx1 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 152: { mpc::Param p = mpc::choiceParam("m2src","Mtx2 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 153: { mpc::Param p = mpc::intParam("m2amt","Mtx2 Amount",-64,63,0); p.automatable = true; return p; }
    case 154: { mpc::Param p = mpc::choiceParam("m2dst","Mtx2 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 155: { mpc::Param p = mpc::choiceParam("m3src","Mtx3 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 156: { mpc::Param p = mpc::intParam("m3amt","Mtx3 Amount",-64,63,0); p.automatable = true; return p; }
    case 157: { mpc::Param p = mpc::choiceParam("m3dst","Mtx3 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 158: { mpc::Param p = mpc::choiceParam("m4src","Mtx4 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 159: { mpc::Param p = mpc::intParam("m4amt","Mtx4 Amount",-64,63,0); p.automatable = true; return p; }
    case 160: { mpc::Param p = mpc::choiceParam("m4dst","Mtx4 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 161: { mpc::Param p = mpc::choiceParam("m5src","Mtx5 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 162: { mpc::Param p = mpc::intParam("m5amt","Mtx5 Amount",-64,63,0); p.automatable = true; return p; }
    case 163: { mpc::Param p = mpc::choiceParam("m5dst","Mtx5 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 164: { mpc::Param p = mpc::choiceParam("m6src","Mtx6 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 165: { mpc::Param p = mpc::intParam("m6amt","Mtx6 Amount",-64,63,0); p.automatable = true; return p; }
    case 166: { mpc::Param p = mpc::choiceParam("m6dst","Mtx6 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 167: { mpc::Param p = mpc::choiceParam("m7src","Mtx7 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 168: { mpc::Param p = mpc::intParam("m7amt","Mtx7 Amount",-64,63,0); p.automatable = true; return p; }
    case 169: { mpc::Param p = mpc::choiceParam("m7dst","Mtx7 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 170: { mpc::Param p = mpc::choiceParam("m8src","Mtx8 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 171: { mpc::Param p = mpc::intParam("m8amt","Mtx8 Amount",-64,63,0); p.automatable = true; return p; }
    case 172: { mpc::Param p = mpc::choiceParam("m8dst","Mtx8 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 173: { mpc::Param p = mpc::choiceParam("m9src","Mtx9 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 174: { mpc::Param p = mpc::intParam("m9amt","Mtx9 Amount",-64,63,0); p.automatable = true; return p; }
    case 175: { mpc::Param p = mpc::choiceParam("m9dst","Mtx9 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 176: { mpc::Param p = mpc::choiceParam("m10src","Mtx10 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 177: { mpc::Param p = mpc::intParam("m10amt","Mtx10 Amount",-64,63,0); p.automatable = true; return p; }
    case 178: { mpc::Param p = mpc::choiceParam("m10dst","Mtx10 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 179: { mpc::Param p = mpc::choiceParam("m11src","Mtx11 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 180: { mpc::Param p = mpc::intParam("m11amt","Mtx11 Amount",-64,63,0); p.automatable = true; return p; }
    case 181: { mpc::Param p = mpc::choiceParam("m11dst","Mtx11 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 182: { mpc::Param p = mpc::choiceParam("m12src","Mtx12 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 183: { mpc::Param p = mpc::intParam("m12amt","Mtx12 Amount",-64,63,0); p.automatable = true; return p; }
    case 184: { mpc::Param p = mpc::choiceParam("m12dst","Mtx12 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 185: { mpc::Param p = mpc::choiceParam("m13src","Mtx13 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 186: { mpc::Param p = mpc::intParam("m13amt","Mtx13 Amount",-64,63,0); p.automatable = true; return p; }
    case 187: { mpc::Param p = mpc::choiceParam("m13dst","Mtx13 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 188: { mpc::Param p = mpc::choiceParam("m14src","Mtx14 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 189: { mpc::Param p = mpc::intParam("m14amt","Mtx14 Amount",-64,63,0); p.automatable = true; return p; }
    case 190: { mpc::Param p = mpc::choiceParam("m14dst","Mtx14 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 191: { mpc::Param p = mpc::choiceParam("m15src","Mtx15 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 192: { mpc::Param p = mpc::intParam("m15amt","Mtx15 Amount",-64,63,0); p.automatable = true; return p; }
    case 193: { mpc::Param p = mpc::choiceParam("m15dst","Mtx15 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 194: { mpc::Param p = mpc::choiceParam("m16src","Mtx16 Source",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 195: { mpc::Param p = mpc::intParam("m16amt","Mtx16 Amount",-64,63,0); p.automatable = true; return p; }
    case 196: { mpc::Param p = mpc::choiceParam("m16dst","Mtx16 Dest",{"Pitch","O1 Pitch","O1 FM","O1 PW","O2 Pitch","O2 FM","O2 PW","O3 Pitch","O3 FM","O3 PW","O1 Level","O1 Bal","O2 Level","O2 Bal","O3 Level","O3 Bal","Ring Level","Ring Bal","Noise Level","Noise Bal","F1 Cutoff","F1 Reson","F1 FM","F1 Drive","F1 Pan","F2 Cutoff","F2 Reson","F2 FM","F2 Drive","F2 Pan","Volume","LFO1 Speed","LFO2 Speed","LFO3 Speed","FE Attack","FE Decay","FE Sust","FE Release","AE Attack","AE Decay","AE Sust","AE Release","E3 Attack","E3 Decay","E3 Sust","E3 Release","E4 Attack","E4 Decay","E4 Sust","E4 Release","M1 Amount","M2 Amount","M3 Amount","M4 Amount"},0); p.automatable = true; return p; }
    case 197: { mpc::Param p = mpc::choiceParam("md1a","Modif1 A",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 198: { mpc::Param p = mpc::choiceParam("md1b","Modif1 B",{"const","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 199: { mpc::Param p = mpc::choiceParam("md1op","Modif1 Op",{"+","-","*","XOR","OR","AND","min","MAX"},0); p.automatable = true; return p; }
    case 200: { mpc::Param p = mpc::intParam("md1c","Modif1 Const",0,127,0); p.automatable = true; return p; }
    case 201: { mpc::Param p = mpc::choiceParam("md2a","Modif2 A",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 202: { mpc::Param p = mpc::choiceParam("md2b","Modif2 B",{"const","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 203: { mpc::Param p = mpc::choiceParam("md2op","Modif2 Op",{"+","-","*","XOR","OR","AND","min","MAX"},0); p.automatable = true; return p; }
    case 204: { mpc::Param p = mpc::intParam("md2c","Modif2 Const",0,127,0); p.automatable = true; return p; }
    case 205: { mpc::Param p = mpc::choiceParam("md3a","Modif3 A",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 206: { mpc::Param p = mpc::choiceParam("md3b","Modif3 B",{"const","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 207: { mpc::Param p = mpc::choiceParam("md3op","Modif3 Op",{"+","-","*","XOR","OR","AND","min","MAX"},0); p.automatable = true; return p; }
    case 208: { mpc::Param p = mpc::intParam("md3c","Modif3 Const",0,127,0); p.automatable = true; return p; }
    case 209: { mpc::Param p = mpc::choiceParam("md4a","Modif4 A",{"off","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 210: { mpc::Param p = mpc::choiceParam("md4b","Modif4 B",{"const","LFO1","LFO1*MW","LFO2","LFO2*Prs","LFO3","FilterEnv","AmpEnv","Env3","Env4","Keytrack","Velocity","Rel Velo","Pressure","Poly Prs","Pitchbend","Modwheel","Sustain","Foot Ctr","BreathCtr","Control W","Control X","Control Y","Control Z","Unisono V","Modifier 1","Modifier 2","Modifier 3","Modifier 4","minimum","MAXIMUM"},0); p.automatable = true; return p; }
    case 211: { mpc::Param p = mpc::choiceParam("md4op","Modif4 Op",{"+","-","*","XOR","OR","AND","min","MAX"},0); p.automatable = true; return p; }
    case 212: { mpc::Param p = mpc::intParam("md4c","Modif4 Const",0,127,0); p.automatable = true; return p; }
    case 213: { mpc::Param p = mpc::choiceParam("x1type","FX1 Type",{"Bypass","Chorus","Flanger","Phaser","Overdrive","Triple FX"},0); p.automatable = true; return p; }
    case 214: { mpc::Param p = mpc::intParam("x1mix","FX1 Mix",0,127,64); p.automatable = true; return p; }
    case 215: { mpc::Param p = mpc::intParam("x1p1","FX1 P1",0,127,40); p.automatable = true; return p; }
    case 216: { mpc::Param p = mpc::intParam("x1p2","FX1 P2",0,127,64); p.automatable = true; return p; }
    case 217: { mpc::Param p = mpc::intParam("x1p3","FX1 P3",0,127,64); p.automatable = true; return p; }
    case 218: { mpc::Param p = mpc::intParam("x1p4","FX1 P4",0,127,64); p.automatable = true; return p; }
    case 219: { mpc::Param p = mpc::intParam("x1p5","FX1 P5",0,127,64); p.automatable = true; return p; }
    case 220: { mpc::Param p = mpc::intParam("x1p6","FX1 P6",0,127,64); p.automatable = true; return p; }
    case 221: { mpc::Param p = mpc::intParam("x1p7","FX1 P7",0,127,40); p.automatable = true; return p; }
    case 222: { mpc::Param p = mpc::choiceParam("x2type","FX2 Type",{"Bypass","Chorus","Flanger","Phaser","Overdrive","Triple FX","Delay","Clk Delay","Reverb"},0); p.automatable = true; return p; }
    case 223: { mpc::Param p = mpc::intParam("x2mix","FX2 Mix",0,127,64); p.automatable = true; return p; }
    case 224: { mpc::Param p = mpc::intParam("x2p1","FX2 P1",0,127,40); p.automatable = true; return p; }
    case 225: { mpc::Param p = mpc::intParam("x2p2","FX2 P2",0,127,64); p.automatable = true; return p; }
    case 226: { mpc::Param p = mpc::intParam("x2p3","FX2 P3",0,127,64); p.automatable = true; return p; }
    case 227: { mpc::Param p = mpc::intParam("x2p4","FX2 P4",0,127,64); p.automatable = true; return p; }
    case 228: { mpc::Param p = mpc::intParam("x2p5","FX2 P5",0,127,64); p.automatable = true; return p; }
    case 229: { mpc::Param p = mpc::intParam("x2p6","FX2 P6",0,127,64); p.automatable = true; return p; }
    case 230: { mpc::Param p = mpc::intParam("x2p7","FX2 P7",0,127,40); p.automatable = true; return p; }
    case 231: { mpc::Param p = mpc::choiceParam("arpmode","Arp Mode",{"off","on","One Shot","Hold"},0); p.automatable = true; return p; }
    case 232: { mpc::Param p = mpc::choiceParam("arpclock","Arp Clock",{"1/96","1/48","1/32","1/16T","1/32.","1/16","1/8T","1/16.","1/8","1/4T","1/8.","1/4","1/2T","1/4.","1/2","1/1T","1/2.","1/1"},5); p.automatable = true; return p; }
    case 233: { mpc::Param p = mpc::intParam("arptempo","Arp Tempo",39,300,39); p.automatable = true; return p; }
    case 234: { mpc::Param p = mpc::choiceParam("arppat","Arp Pattern",{"off","User","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15"},0); p.automatable = true; return p; }
    case 235: { mpc::Param p = mpc::choiceParam("arpdir","Arp Direction",{"Up","Down","Alt Up","Alt Down"},0); p.automatable = true; return p; }
    case 236: { mpc::Param p = mpc::intParam("arpoct","Arp Octaves",1,10,1); p.automatable = true; return p; }
    case 237: { mpc::Param p = mpc::choiceParam("arplen","Arp Length",{"1/96","1/48","1/32","1/16T","1/32.","1/16","1/8T","1/16.","1/8","1/4T","1/8.","1/4","1/2T","1/4.","1/2","1/1T","1/2.","1/1","legato"},5); p.automatable = true; return p; }
    case 238: { mpc::Param p = mpc::intParam("arptf","Arp Timing",0,127,0); p.automatable = true; return p; }
    case 239: { mpc::Param p = mpc::choiceParam("arpvel","Arp Velocity",{"Each Note","First Note","Last Note","fix 32","fix 64","fix 100","fix 127"},0); p.automatable = true; return p; }
    case 240: { mpc::Param p = mpc::intParam("arpplen","Arp PatLen",1,16,16); p.automatable = true; return p; }
    case 241: { mpc::Param p = mpc::choiceParam("arpreset","Arp PatReset",{"Off","On"},0); p.automatable = true; return p; }
    case 242: { mpc::Param p = mpc::choiceParam("s1st","Step1 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 243: { mpc::Param p = mpc::choiceParam("s1ac","Step1 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 244: { mpc::Param p = mpc::choiceParam("s1gl","Step1 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 245: { mpc::Param p = mpc::choiceParam("s1tm","Step1 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 246: { mpc::Param p = mpc::choiceParam("s1ln","Step1 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 247: { mpc::Param p = mpc::choiceParam("s2st","Step2 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 248: { mpc::Param p = mpc::choiceParam("s2ac","Step2 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 249: { mpc::Param p = mpc::choiceParam("s2gl","Step2 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 250: { mpc::Param p = mpc::choiceParam("s2tm","Step2 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 251: { mpc::Param p = mpc::choiceParam("s2ln","Step2 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 252: { mpc::Param p = mpc::choiceParam("s3st","Step3 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 253: { mpc::Param p = mpc::choiceParam("s3ac","Step3 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 254: { mpc::Param p = mpc::choiceParam("s3gl","Step3 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 255: { mpc::Param p = mpc::choiceParam("s3tm","Step3 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 256: { mpc::Param p = mpc::choiceParam("s3ln","Step3 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 257: { mpc::Param p = mpc::choiceParam("s4st","Step4 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 258: { mpc::Param p = mpc::choiceParam("s4ac","Step4 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 259: { mpc::Param p = mpc::choiceParam("s4gl","Step4 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 260: { mpc::Param p = mpc::choiceParam("s4tm","Step4 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 261: { mpc::Param p = mpc::choiceParam("s4ln","Step4 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 262: { mpc::Param p = mpc::choiceParam("s5st","Step5 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 263: { mpc::Param p = mpc::choiceParam("s5ac","Step5 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 264: { mpc::Param p = mpc::choiceParam("s5gl","Step5 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 265: { mpc::Param p = mpc::choiceParam("s5tm","Step5 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 266: { mpc::Param p = mpc::choiceParam("s5ln","Step5 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 267: { mpc::Param p = mpc::choiceParam("s6st","Step6 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 268: { mpc::Param p = mpc::choiceParam("s6ac","Step6 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 269: { mpc::Param p = mpc::choiceParam("s6gl","Step6 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 270: { mpc::Param p = mpc::choiceParam("s6tm","Step6 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 271: { mpc::Param p = mpc::choiceParam("s6ln","Step6 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 272: { mpc::Param p = mpc::choiceParam("s7st","Step7 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 273: { mpc::Param p = mpc::choiceParam("s7ac","Step7 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 274: { mpc::Param p = mpc::choiceParam("s7gl","Step7 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 275: { mpc::Param p = mpc::choiceParam("s7tm","Step7 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 276: { mpc::Param p = mpc::choiceParam("s7ln","Step7 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 277: { mpc::Param p = mpc::choiceParam("s8st","Step8 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 278: { mpc::Param p = mpc::choiceParam("s8ac","Step8 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 279: { mpc::Param p = mpc::choiceParam("s8gl","Step8 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 280: { mpc::Param p = mpc::choiceParam("s8tm","Step8 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 281: { mpc::Param p = mpc::choiceParam("s8ln","Step8 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 282: { mpc::Param p = mpc::choiceParam("s9st","Step9 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 283: { mpc::Param p = mpc::choiceParam("s9ac","Step9 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 284: { mpc::Param p = mpc::choiceParam("s9gl","Step9 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 285: { mpc::Param p = mpc::choiceParam("s9tm","Step9 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 286: { mpc::Param p = mpc::choiceParam("s9ln","Step9 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 287: { mpc::Param p = mpc::choiceParam("s10st","Step10 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 288: { mpc::Param p = mpc::choiceParam("s10ac","Step10 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 289: { mpc::Param p = mpc::choiceParam("s10gl","Step10 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 290: { mpc::Param p = mpc::choiceParam("s10tm","Step10 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 291: { mpc::Param p = mpc::choiceParam("s10ln","Step10 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 292: { mpc::Param p = mpc::choiceParam("s11st","Step11 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 293: { mpc::Param p = mpc::choiceParam("s11ac","Step11 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 294: { mpc::Param p = mpc::choiceParam("s11gl","Step11 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 295: { mpc::Param p = mpc::choiceParam("s11tm","Step11 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 296: { mpc::Param p = mpc::choiceParam("s11ln","Step11 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 297: { mpc::Param p = mpc::choiceParam("s12st","Step12 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 298: { mpc::Param p = mpc::choiceParam("s12ac","Step12 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 299: { mpc::Param p = mpc::choiceParam("s12gl","Step12 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 300: { mpc::Param p = mpc::choiceParam("s12tm","Step12 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 301: { mpc::Param p = mpc::choiceParam("s12ln","Step12 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 302: { mpc::Param p = mpc::choiceParam("s13st","Step13 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 303: { mpc::Param p = mpc::choiceParam("s13ac","Step13 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 304: { mpc::Param p = mpc::choiceParam("s13gl","Step13 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 305: { mpc::Param p = mpc::choiceParam("s13tm","Step13 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 306: { mpc::Param p = mpc::choiceParam("s13ln","Step13 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 307: { mpc::Param p = mpc::choiceParam("s14st","Step14 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 308: { mpc::Param p = mpc::choiceParam("s14ac","Step14 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 309: { mpc::Param p = mpc::choiceParam("s14gl","Step14 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 310: { mpc::Param p = mpc::choiceParam("s14tm","Step14 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 311: { mpc::Param p = mpc::choiceParam("s14ln","Step14 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 312: { mpc::Param p = mpc::choiceParam("s15st","Step15 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 313: { mpc::Param p = mpc::choiceParam("s15ac","Step15 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 314: { mpc::Param p = mpc::choiceParam("s15gl","Step15 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 315: { mpc::Param p = mpc::choiceParam("s15tm","Step15 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 316: { mpc::Param p = mpc::choiceParam("s15ln","Step15 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 317: { mpc::Param p = mpc::choiceParam("s16st","Step16 Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = false; return p; }
    case 318: { mpc::Param p = mpc::choiceParam("s16ac","Step16 Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 319: { mpc::Param p = mpc::choiceParam("s16gl","Step16 Glide",{"Off","On"},0); p.automatable = false; return p; }
    case 320: { mpc::Param p = mpc::choiceParam("s16tm","Step16 Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 321: { mpc::Param p = mpc::choiceParam("s16ln","Step16 Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = false; return p; }
    case 322: { mpc::Param p = mpc::choiceParam("oscsel","Osc Select",{"1","2","3"},0); p.automatable = false; return p; }
    case 323: { mpc::Param p = mpc::choiceParam("filsel","Filter Sel",{"1","2"},0); p.automatable = false; return p; }
    case 324: { mpc::Param p = mpc::choiceParam("modsel","Mod Row",{"Filter Env","Amp Env","LFO","Matrix"},0); p.automatable = false; return p; }
    case 325: { mpc::Param p = mpc::intParam("mslot","Matrix Slot",1,16,1); p.automatable = false; return p; }
    case 326: { mpc::Param p = mpc::choiceParam("screen","Screen",{"Play","Osc","Filter","Mod","Effects","Arp"},0); p.automatable = false; return p; }
    case 327: { mpc::Param p = mpc::intParam("page","Select",1,16,1); p.automatable = false; return p; }
    case 328: { mpc::Param p = mpc::intParam("steppos","Step Position",1,16,1); p.automatable = true; return p; }
    case 329: { mpc::Param p = mpc::floatParam("k1","Matrix 1 A",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 330: { mpc::Param p = mpc::floatParam("k2","Matrix 1 B",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 331: { mpc::Param p = mpc::floatParam("k3","Matrix 1 C",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 332: { mpc::Param p = mpc::floatParam("k4","Matrix 1 D",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 333: { mpc::Param p = mpc::floatParam("k5","Matrix 2 A",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 334: { mpc::Param p = mpc::floatParam("k6","Matrix 2 B",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 335: { mpc::Param p = mpc::floatParam("k7","Matrix 2 C",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 336: { mpc::Param p = mpc::floatParam("k8","Matrix 2 D",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 337: { mpc::Param p = mpc::floatParam("k9","Matrix 3 A",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 338: { mpc::Param p = mpc::floatParam("k10","Matrix 3 B",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 339: { mpc::Param p = mpc::floatParam("k11","Matrix 3 C",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 340: { mpc::Param p = mpc::floatParam("k12","Matrix 3 D",0.0f,1.0f,0.0f,"",3); p.automatable = true; return p; }
    case 341: { mpc::Param p = mpc::floatParam("da","Display A",0.0f,1.0f,0.0f,"",3); p.automatable = false; return p; }
    case 342: { mpc::Param p = mpc::floatParam("db","Display B",0.0f,1.0f,0.0f,"",3); p.automatable = false; return p; }
    case 343: { mpc::Param p = mpc::choiceParam("est","Edit Type",{"normal","pause","previous","first","last","first+last","chord","random"},0); p.automatable = true; return p; }
    case 344: { mpc::Param p = mpc::choiceParam("eac","Edit Accent",{"silent","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = true; return p; }
    case 345: { mpc::Param p = mpc::choiceParam("egl","Edit Glide",{"Off","On"},0); p.automatable = true; return p; }
    case 346: { mpc::Param p = mpc::choiceParam("etm","Edit Timing",{"random","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = true; return p; }
    case 347: { mpc::Param p = mpc::choiceParam("eln","Edit Length",{"legato","-3","-2","-1","0","+1","+2","+3"},4); p.automatable = true; return p; }
    case 348: { mpc::Param p = mpc::intParam("g0","Graph 0",0,65,0); p.automatable = false; return p; }
    case 349: { mpc::Param p = mpc::intParam("g1","Graph 1",0,65,0); p.automatable = false; return p; }
    case 350: { mpc::Param p = mpc::intParam("g2","Graph 2",0,65,0); p.automatable = false; return p; }
    case 351: { mpc::Param p = mpc::intParam("g3","Graph 3",0,65,0); p.automatable = false; return p; }
    case 352: { mpc::Param p = mpc::intParam("g4","Graph 4",0,65,0); p.automatable = false; return p; }
    case 353: { mpc::Param p = mpc::intParam("g5","Graph 5",0,65,0); p.automatable = false; return p; }
    case 354: { mpc::Param p = mpc::intParam("g6","Graph 6",0,65,0); p.automatable = false; return p; }
    case 355: { mpc::Param p = mpc::intParam("g7","Graph 7",0,65,0); p.automatable = false; return p; }
    case 356: { mpc::Param p = mpc::intParam("g8","Graph 8",0,65,0); p.automatable = false; return p; }
    case 357: { mpc::Param p = mpc::intParam("g9","Graph 9",0,65,0); p.automatable = false; return p; }
    case 358: { mpc::Param p = mpc::intParam("g10","Graph 10",0,65,0); p.automatable = false; return p; }
    case 359: { mpc::Param p = mpc::intParam("g11","Graph 11",0,65,0); p.automatable = false; return p; }
    case 360: { mpc::Param p = mpc::intParam("g12","Graph 12",0,65,0); p.automatable = false; return p; }
    case 361: { mpc::Param p = mpc::intParam("g13","Graph 13",0,65,0); p.automatable = false; return p; }
    case 362: { mpc::Param p = mpc::intParam("g14","Graph 14",0,65,0); p.automatable = false; return p; }
    case 363: { mpc::Param p = mpc::intParam("g15","Graph 15",0,65,0); p.automatable = false; return p; }
    case 364: { mpc::Param p = mpc::intParam("g16","Graph 16",0,65,0); p.automatable = false; return p; }
    case 365: { mpc::Param p = mpc::intParam("g17","Graph 17",0,65,0); p.automatable = false; return p; }
    case 366: { mpc::Param p = mpc::intParam("g18","Graph 18",0,65,0); p.automatable = false; return p; }
    case 367: { mpc::Param p = mpc::intParam("g19","Graph 19",0,65,0); p.automatable = false; return p; }
    case 368: { mpc::Param p = mpc::intParam("g20","Graph 20",0,65,0); p.automatable = false; return p; }
    case 369: { mpc::Param p = mpc::intParam("g21","Graph 21",0,65,0); p.automatable = false; return p; }
    case 370: { mpc::Param p = mpc::intParam("g22","Graph 22",0,65,0); p.automatable = false; return p; }
    case 371: { mpc::Param p = mpc::intParam("g23","Graph 23",0,65,0); p.automatable = false; return p; }
    case 372: { mpc::Param p = mpc::intParam("g24","Graph 24",0,65,0); p.automatable = false; return p; }
    case 373: { mpc::Param p = mpc::intParam("g25","Graph 25",0,65,0); p.automatable = false; return p; }
    case 374: { mpc::Param p = mpc::intParam("g26","Graph 26",0,65,0); p.automatable = false; return p; }
    case 375: { mpc::Param p = mpc::intParam("g27","Graph 27",0,65,0); p.automatable = false; return p; }
    case 376: { mpc::Param p = mpc::intParam("g28","Graph 28",0,65,0); p.automatable = false; return p; }
    case 377: { mpc::Param p = mpc::intParam("g29","Graph 29",0,65,0); p.automatable = false; return p; }
    case 378: { mpc::Param p = mpc::intParam("g30","Graph 30",0,65,0); p.automatable = false; return p; }
    case 379: { mpc::Param p = mpc::intParam("g31","Graph 31",0,65,0); p.automatable = false; return p; }
    case 380: { mpc::Param p = mpc::intParam("g32","Graph 32",0,65,0); p.automatable = false; return p; }
    case 381: { mpc::Param p = mpc::intParam("g33","Graph 33",0,65,0); p.automatable = false; return p; }
    case 382: { mpc::Param p = mpc::intParam("g34","Graph 34",0,65,0); p.automatable = false; return p; }
    case 383: { mpc::Param p = mpc::intParam("g35","Graph 35",0,65,0); p.automatable = false; return p; }
    case 384: { mpc::Param p = mpc::intParam("g36","Graph 36",0,65,0); p.automatable = false; return p; }
    case 385: { mpc::Param p = mpc::intParam("g37","Graph 37",0,65,0); p.automatable = false; return p; }
    case 386: { mpc::Param p = mpc::intParam("g38","Graph 38",0,65,0); p.automatable = false; return p; }
    case 387: { mpc::Param p = mpc::intParam("g39","Graph 39",0,65,0); p.automatable = false; return p; }
    case 388: { mpc::Param p = mpc::intParam("g40","Graph 40",0,65,0); p.automatable = false; return p; }
    case 389: { mpc::Param p = mpc::intParam("g41","Graph 41",0,65,0); p.automatable = false; return p; }
    case 390: { mpc::Param p = mpc::intParam("g42","Graph 42",0,65,0); p.automatable = false; return p; }
    case 391: { mpc::Param p = mpc::intParam("g43","Graph 43",0,65,0); p.automatable = false; return p; }
    case 392: { mpc::Param p = mpc::intParam("g44","Graph 44",0,65,0); p.automatable = false; return p; }
    case 393: { mpc::Param p = mpc::intParam("g45","Graph 45",0,65,0); p.automatable = false; return p; }
    case 394: { mpc::Param p = mpc::intParam("g46","Graph 46",0,65,0); p.automatable = false; return p; }
    case 395: { mpc::Param p = mpc::intParam("g47","Graph 47",0,65,0); p.automatable = false; return p; }
    case 396: { mpc::Param p = mpc::intParam("g48","Graph 48",0,65,0); p.automatable = false; return p; }
    case 397: { mpc::Param p = mpc::intParam("g49","Graph 49",0,65,0); p.automatable = false; return p; }
    case 398: { mpc::Param p = mpc::intParam("g50","Graph 50",0,65,0); p.automatable = false; return p; }
    case 399: { mpc::Param p = mpc::intParam("g51","Graph 51",0,65,0); p.automatable = false; return p; }
    case 400: { mpc::Param p = mpc::intParam("g52","Graph 52",0,65,0); p.automatable = false; return p; }
    case 401: { mpc::Param p = mpc::intParam("g53","Graph 53",0,65,0); p.automatable = false; return p; }
    case 402: { mpc::Param p = mpc::intParam("g54","Graph 54",0,65,0); p.automatable = false; return p; }
    case 403: { mpc::Param p = mpc::intParam("g55","Graph 55",0,65,0); p.automatable = false; return p; }
    case 404: { mpc::Param p = mpc::intParam("g56","Graph 56",0,65,0); p.automatable = false; return p; }
    case 405: { mpc::Param p = mpc::intParam("g57","Graph 57",0,65,0); p.automatable = false; return p; }
    case 406: { mpc::Param p = mpc::intParam("g58","Graph 58",0,65,0); p.automatable = false; return p; }
    case 407: { mpc::Param p = mpc::intParam("g59","Graph 59",0,65,0); p.automatable = false; return p; }
    case 408: { mpc::Param p = mpc::intParam("g60","Graph 60",0,65,0); p.automatable = false; return p; }
    case 409: { mpc::Param p = mpc::intParam("g61","Graph 61",0,65,0); p.automatable = false; return p; }
    case 410: { mpc::Param p = mpc::intParam("g62","Graph 62",0,65,0); p.automatable = false; return p; }
    case 411: { mpc::Param p = mpc::intParam("g63","Graph 63",0,65,0); p.automatable = false; return p; }
    case 412: { mpc::Param p = mpc::intParam("t_title","Text title",0,16383,0); p.automatable = false; return p; }
    case 413: { mpc::Param p = mpc::intParam("t_pageno","Text pageno",0,16383,0); p.automatable = false; return p; }
    case 414: { mpc::Param p = mpc::intParam("t_namea","Text namea",0,16383,0); p.automatable = false; return p; }
    case 415: { mpc::Param p = mpc::intParam("t_nameb","Text nameb",0,16383,0); p.automatable = false; return p; }
    case 416: { mpc::Param p = mpc::intParam("t_playname","Text playname",0,16383,0); p.automatable = false; return p; }
    default: return {};
    }
}
}
