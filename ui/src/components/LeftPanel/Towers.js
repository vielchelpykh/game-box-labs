import Tower from "./Tower";
import styles from "./Towers.module.css";

function Towers() {
  return (
    <div className={styles.towers}>
      <div className={styles.container}>
        <Tower className={styles.tower} />
        <Tower className={styles.tower} />
        <Tower className={styles.tower} />
        <Tower className={styles.tower} />
        <Tower className={styles.tower} />
      </div>
    </div>
  );
}

export default Towers;
