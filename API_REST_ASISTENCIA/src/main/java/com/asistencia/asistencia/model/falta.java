package com.asistencia.asistencia.model;

import java.time.LocalDate;
import java.time.LocalDateTime;

public class falta {
    private Integer idFalta;
    private Integer idUsuari;
    private Integer idCurs;
    private LocalDate dataFalta;
    private String tipusFalta;
    private Boolean justificada;
    private String motiu;
    private LocalDate dataJustificacio;
    private LocalDateTime dataCreacio;

    public falta() {
    }

    public falta(Integer idFalta, Integer idUsuari, Integer idCurs, LocalDate dataFalta, String tipusFalta,
                 Boolean justificada, String motiu, LocalDate dataJustificacio, LocalDateTime dataCreacio) {
        this.idFalta = idFalta;
        this.idUsuari = idUsuari;
        this.idCurs = idCurs;
        this.dataFalta = dataFalta;
        this.tipusFalta = tipusFalta;
        this.justificada = justificada;
        this.motiu = motiu;
        this.dataJustificacio = dataJustificacio;
        this.dataCreacio = dataCreacio;
    }

    public Integer getIdFalta() {
        return idFalta;
    }

    public void setIdFalta(Integer idFalta) {
        this.idFalta = idFalta;
    }

    public Integer getIdUsuari() {
        return idUsuari;
    }

    public void setIdUsuari(Integer idUsuari) {
        this.idUsuari = idUsuari;
    }

    public Integer getIdCurs() {
        return idCurs;
    }

    public void setIdCurs(Integer idCurs) {
        this.idCurs = idCurs;
    }

    public LocalDate getDataFalta() {
        return dataFalta;
    }

    public void setDataFalta(LocalDate dataFalta) {
        this.dataFalta = dataFalta;
    }

    public String getTipusFalta() {
        return tipusFalta;
    }

    public void setTipusFalta(String tipusFalta) {
        this.tipusFalta = tipusFalta;
    }

    public Boolean getJustificada() {
        return justificada;
    }

    public void setJustificada(Boolean justificada) {
        this.justificada = justificada;
    }

    public String getMotiu() {
        return motiu;
    }

    public void setMotiu(String motiu) {
        this.motiu = motiu;
    }

    public LocalDate getDataJustificacio() {
        return dataJustificacio;
    }

    public void setDataJustificacio(LocalDate dataJustificacio) {
        this.dataJustificacio = dataJustificacio;
    }

    public LocalDateTime getDataCreacio() {
        return dataCreacio;
    }

    public void setDataCreacio(LocalDateTime dataCreacio) {
        this.dataCreacio = dataCreacio;
    }

    @Override
    public String toString() {
        return "Falta [idFalta=" + idFalta + ", idUsuari=" + idUsuari + ", idCurs=" + idCurs + ", dataFalta="
                + dataFalta + ", tipusFalta=" + tipusFalta + ", justificada=" + justificada + ", motiu=" + motiu
                + ", dataJustificacio=" + dataJustificacio + ", dataCreacio=" + dataCreacio + "]";
    }
}