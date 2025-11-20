package com.asistencia.asistencia.repository;

import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.List;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

import com.asistencia.asistencia.model.usuari;

@Repository
public class userRepository {

    @Autowired
    private JdbcTemplate jdbcTemplate;

    private final RowMapper<usuari> usuariRowMapper = new RowMapper<usuari>() {
        @Override
        public usuari mapRow(ResultSet rs, int rowNum) throws SQLException {
            usuari usuari = new usuari();
            usuari.setIdUsuari(rs.getInt("id_usuari"));
            usuari.setTipusUsuari(rs.getString("tipus_usuari"));
            usuari.setNom(rs.getString("nom"));
            usuari.setCognoms(rs.getString("cognoms"));
            usuari.setEmail(rs.getString("email"));
            usuari.setTelefon(rs.getString("telefon"));
            usuari.setDataAlta(rs.getDate("data_alta").toLocalDate());
            usuari.setActiu(rs.getBoolean("actiu"));
            
            int idCurs = rs.getInt("id_curs");
            if (!rs.wasNull()) {
                usuari.setIdCurs(idCurs);
            } else {
                usuari.setIdCurs(null);
            }
            
            return usuari;
        }
    };

    public List<usuari> findAll() {
        String sql = "SELECT * FROM usuaris";
        return jdbcTemplate.query(sql, usuariRowMapper);
    }
}