import styles from "./towerButtons.module.css";
import eye from "./icons/eye.svg";

function InspectLast() {
  return (
    <button className={styles.button}>
      <img src={eye} alt="inspect last element icon" />
      <span>Inspect Last Element</span>
    </button>
  );
}

export default InspectLast;
