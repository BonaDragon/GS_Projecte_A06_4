package com.asistencia.asistencia.model;

import java.time.LocalDateTime;

public class registre {
    private Integer idRegistre;
    private Integer idTargeta;
    private Integer idDispositiu;
    private LocalDateTime dataHora;
    private String tipusRegistre;
    private Boolean confirmat;
    private LocalDateTime dataCreacio;

    public registre() {
    }

    public registre(Integer idRegistre, Integer idTargeta, Integer idDispositiu, LocalDateTime dataHora,
                    String tipusRegistre, Boolean confirmat, LocalDateTime dataCreacio) {
        this.idRegistre = idRegistre;
        this.idTargeta = idTargeta;
        this.idDispositiu = idDispositiu;
        this.dataHora = dataHora;
        this.tipusRegistre = tipusRegistre;
        this.confirmat = confirmat;
        this.dataCreacio = dataCreacio;
    }

    public Integer getIdRegistre() {
        return idRegistre;
    }

    public void setIdRegistre(Integer idRegistre) {
        this.idRegistre = idRegistre;
    }

    public Integer getIdTargeta() {
        return idTargeta;
    }

    public void setIdTargeta(Integer idTargeta) {
        this.idTargeta = idTargeta;
    }

    public Integer getIdDispositiu() {
        return idDispositiu;
    }

    public void setIdDispositiu(Integer idDispositiu) {
        this.idDispositiu = idDispositiu;
    }

    public LocalDateTime getDataHora() {
        return dataHora;
    }

    public void setDataHora(LocalDateTime dataHora) {
        this.dataHora = dataHora;
    }

    public String getTipusRegistre() {
        return tipusRegistre;
    }

    public void setTipusRegistre(String tipusRegistre) {
        this.tipusRegistre = tipusRegistre;
    }

    public Boolean getConfirmat() {
        return confirmat;
    }

    public void setConfirmat(Boolean confirmat) {
        this.confirmat = confirmat;
    }

    public LocalDateTime getDataCreacio() {
        return dataCreacio;
    }

    public void setDataCreacio(LocalDateTime dataCreacio) {
        this.dataCreacio = dataCreacio;
    }

    @Override
    public String toString() {
        return "Registre [idRegistre=" + idRegistre + ", idTargeta=" + idTargeta + ", idDispositiu=" + idDispositiu
                + ", dataHora=" + dataHora + ", tipusRegistre=" + tipusRegistre + ", confirmat=" + confirmat
                + ", dataCreacio=" + dataCreacio + "]";
    }
}
